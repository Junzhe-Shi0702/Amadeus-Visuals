"""离线转换长版 42 组 AMCAST01，目标 Blender 2.93.18。"""
import argparse
import json
import math
import sys
from pathlib import Path
from time import monotonic

import bpy
import numpy as np
from mathutils import Matrix, Vector

MATERIALS = {}
PICTURES = {}
CEL_SHADERS = {}
PREVIEW_MAP = None
CEL_PREFIX = "~cel#"
CEL_UV = "图像取景"
CEL_STYLES = ("屏幕", "纸面", "贴膜", "原画", "玻璃")
SURFACES = ("素面", "金属", "石材", "晶体", "外壳", "翼面", "花瓣", "叶面", "水面", "夜色", "虹彩",
            "陶瓷", "织物", "岩石", "鳞片", "核心", "保留", "玻璃", "光源", "行星", "环带", "炽光", "薄膜", "象牙",
            "光学玻璃", "反射层", "感光片", "显像管", "显示片", "介质", "湿面", "水滴", "保留", "面板", "面板", "水膜",
            "光路", "轨道", "刻丝", "锁扣", "皮层玻璃", "光纤", "刻线")
COUNT = 42
OPTICAL = {24, 31, 35, 40}
MOTION = {"pz29_clasp", "pz29_saddle", "d31_door", "d31_strap", "d31_slide", "d31_seat", "d31_tongue",
          "d31_release", "yr38_pawl", "yr38_die", "yr38_month", "v34_key", "v34_needle", "d41_wheel",
          "a42_stop", "a42_rail", "a42_tray", "a42_cell", "gp28_left", "gp28_right", "rn26_door", "rn26_latch"}
AXIS = Matrix(((1, 0, 0, 0), (0, 0, -1, 0), (0, 1, 0, 0), (0, 0, 0, 1)))
ONE = np.ones(4, dtype=np.float32)


def parse():
    p = argparse.ArgumentParser(description="建立可编辑模型册，或验证保存后的实例与网格")
    p.add_argument("folder", type=Path)
    p.add_argument("file", type=Path)
    p.add_argument("--partial", action="store_true", help="仅用于试转部分编号")
    p.add_argument("--check", action="store_true", help="重新打开并检查已导出的模型册")
    p.add_argument("--preview", type=Path, help="回读后在该目录输出指定组的抽查图")
    p.add_argument("--preview-mode", choices=("auto","workbench","eevee"), default="auto",
                   help="默认有图层的组用 Eevee，其余用工作台")
    p.add_argument("--ids", default="29,31,34,42", help="抽查编号，逗号分隔")
    return p.parse_args(sys.argv[sys.argv.index("--")+1:])


def catalog(args):
    doc = json.loads((args.folder / "manifest.json").read_text("utf8"))
    path = args.folder / doc["binary"]
    if doc["format"] != "AMCAST01" or path.stat().st_size != doc["bytes"]:
        raise ValueError("清单版本或几何文件长度不符")
    data = np.memmap(path, dtype="u1", mode="r")
    if bytes(data[:8]) != b"AMCAST01":
        raise ValueError("几何文件头不符")
    ids = [a["id"] for a in doc["assets"]]
    if not ids or len(set(ids)) != len(ids) or any(i<1 or i>COUNT for i in ids) or (not args.partial and sorted(ids) != list(range(1, COUNT+1))):
        raise ValueError("物件编号缺失或重复")
    offset = 8
    used = set()
    for a in doc["assets"]:
        if not a["meshes"]:
            raise ValueError("物件无实例")
        for r in a["meshes"]:
            if r["name"].startswith(CEL_PREFIX):
                used.add(r["name"][len(CEL_PREFIX):])
            if r["name"]=="~jp_type" or r["name"].startswith(("a42_slice_", "~a42_lens_")):
                raise ValueError("未转换的字片或特效切片")
            if offset != r["offset"]:
                raise ValueError("几何偏移量不符")
            offset += r["vertices"]*64 + r["faces"]*12 + r["instances"]*96
    if offset != len(data):
        raise ValueError("几何文件末尾不符")
    photos = {}
    for picture in doc.get("images", []):
        stem = picture["id"]
        if (not stem or "/" in stem or "\\" in stem or stem in photos or
                picture["path"] != f"images/{stem}.png" or
                min(picture["width"], picture["height"], picture["bytes"]) <= 0):
            raise ValueError("图片清单错误 "+stem)
        photos[stem] = picture
    if set(photos) != used:
        raise ValueError("图层与附件清单不符，请用新版导出器重建中间包")
    return data, sorted(doc["assets"], key=lambda a: a["id"]), photos


def arrays(data, r):
    off, nv, nf = r["offset"], r["vertices"], r["faces"]
    vertices = np.ndarray((nv, 16), "<f4", data, off)
    faces = np.ndarray((nf, 3), "<i4", data, off+64*nv)
    items = np.ndarray((r["instances"], 24), "<f4", data, off+64*nv+12*nf)
    if (not np.isfinite(vertices).all() or not np.isfinite(items).all() or faces.min()<0 or faces.max()>=nv
            or np.any(vertices[:,11]==16) or np.any(vertices[:,11]==32)):
        raise ValueError("无效顶点、实例或三角面 "+r["name"])
    if r["name"].startswith(CEL_PREFIX):
        crop = items[:,20:24]
        if (np.any(vertices[:,11] != 45) or np.any(crop[:, :2] < 0) or np.any(crop[:, 2:] > 1)
                or np.any(crop[:, :2] >= crop[:, 2:]) or np.any(items[:,16] < 0)
                or np.any(items[:,18] <= 0) or np.any(items[:,18] > 1)
                or not np.isin(items[:,17], range(len(CEL_STYLES))).all()):
            raise ValueError("贴图实例参数无效 "+r["name"])
    return vertices, faces, items


def affine(a):
    return a[:, :16].reshape(-1, 4, 4).transpose(0, 2, 1)


def field(mesh, name, data):
    is_vector = data.ndim == 2
    attr = mesh.attributes.new(name, "FLOAT_VECTOR" if is_vector else "FLOAT", "POINT")
    attr.data.foreach_set("vector" if is_vector else "value", np.ascontiguousarray(data, np.float32).ravel())


def preview_map():
    """工作台的纹理模式不读顶点色。用一个内置色表把常规材质也显示为源模型颜色。"""
    global PREVIEW_MAP
    if PREVIEW_MAP is None:
        image = bpy.data.images.new("内置 · 工作台色表",256,128,alpha=False)
        values = np.arange(32**3,dtype=np.int32)
        palette = np.ones((len(values),4),np.float32)
        for i in range(3):
            palette[:,i] = ((values >> (5*i)) & 31) / 31.
        image.colorspace_settings.name = "sRGB"
        image.pixels.foreach_set(palette.ravel())
        image.update()
        image.pack()
        image["内置预览色表"] = 1
        PREVIEW_MAP = image
    return PREVIEW_MAP


def shader(key, optical=False):
    entry = (key, optical)
    if entry in MATERIALS:
        return MATERIALS[entry]
    if key is None:
        name = "光学玻璃与镀膜" if optical else "逐顶点颜色与材质"
        rgb, rough, metal, emit = (.36, .42, .52), .45, .04, 0.
    else:
        rgb, kind, rough, metal, emit = key[:3], int(key[3]), *key[4:]
        name = (SURFACES[kind] if 0 <= kind < len(SURFACES) else "表面") + " %04d" % (len(MATERIALS)+1)
    mat = bpy.data.materials.new(name)
    mat.use_nodes = True
    mat.diffuse_color = (*rgb, 1)
    mat.roughness = rough
    mat.metallic = metal
    graph = mat.node_tree
    bsdf = graph.nodes["Principled BSDF"]
    for slot, value in (("Base Color", (*rgb, 1)), ("Roughness", rough), ("Metallic", metal),
                        ("Emission", (*rgb, 1)), ("Emission Strength", emit)):
        bsdf.inputs[slot].default_value = value
    if optical:
        mat["独立光学件"] = 1
        mat.blend_method = "BLEND"
        mat.shadow_method = "NONE"
        mat.show_transparent_back = False
        mat.use_screen_refraction = True
        mat.diffuse_color = (*rgb, .31)
        bsdf.inputs["Transmission"].default_value = .67
        bsdf.inputs["Alpha"].default_value = .35
        bsdf.inputs["IOR"].default_value = 1.46
    if key is None:
        # 2.93 的 Eevee 不读取任意点向量。用三层非活动 UV 保存浮点数，避免颜色量化和发光截断。
        def pair(name, y):
            node = graph.nodes.new("ShaderNodeUVMap")
            node.uv_map = name
            node.location = (-1130,y)
            split = graph.nodes.new("ShaderNodeSeparateXYZ")
            split.location = (-856,y)
            graph.links.new(node.outputs["UV"],split.inputs[0])
            return split.outputs[0], split.outputs[1]
        red,green = pair("线性红绿",300)
        blue,roughness = pair("线性蓝与粗糙度",50)
        metallic,emission = pair("金属度与发光",-220)
        rgb_node = graph.nodes.new("ShaderNodeCombineXYZ")
        rgb_node.location = (-520,300)
        for k,v in enumerate((red,green,blue)):
            graph.links.new(v,rgb_node.inputs[k])
        for slot in ("Base Color", "Emission"):
            graph.links.new(rgb_node.outputs[0], bsdf.inputs[slot])
        for value,slot in zip((roughness,metallic,emission),("Roughness","Metallic","Emission Strength")):
            graph.links.new(value,bsdf.inputs[slot])
        if PICTURES:
            # 只供工作台读取。Eevee 与 Cycles 仍使用上面的浮点属性链。
            tex = graph.nodes.new("ShaderNodeTexImage")
            tex.location = (-1130,-530)
            tex.label = "工作台专用，不接入渲染"
            tex.image = preview_map()
            tex.interpolation = "Closest"
            graph.nodes.active = tex
    MATERIALS[entry] = mat
    return mat


def swatches(mesh, vertices, tri):
    colors = vertices[:, 8:15]
    # 工作台预览色，独立于用于材质节点的原线性值。
    rgb = np.maximum(colors[:, :3], 0.)
    srgb = np.where(rgb <= .0031308, rgb*12.92, 1.055*rgb**(1/2.4)-.055)
    values = np.ones((len(vertices), 4), np.float32)
    values[:, :3] = np.clip(srgb, 0, 1)
    mesh.vertex_colors.new(name="预览色").data.foreach_set("color", values[tri.ravel()].ravel())
    packed = np.ascontiguousarray(colors).view("V28").reshape(-1)
    rows = packed[tri[:, 0]]
    gradient = np.any(rows != packed[tri[:, 1]]) or np.any(rows != packed[tri[:, 2]])
    if not gradient:
        palette, remap = np.unique(rows, return_inverse=True)
        if len(palette) <= 20 and len(MATERIALS) < 384:
            for row in palette.view("<f4").reshape(-1, 7):
                mesh.materials.append(shader(tuple(float(x) for x in row), int(row[3]) in OPTICAL))
            mesh.polygons.foreach_set("material_index", remap.astype(np.int32))
            return
    for uv_name, pair in (("线性红绿",(0,1)),("线性蓝与粗糙度",(2,4)),("金属度与发光",(5,6))):
        uv = mesh.uv_layers.new(name=uv_name)
        uv.data.foreach_set("uv",colors[:,pair][tri.ravel()].ravel())
    mesh.uv_layers.active_index = 0
    mesh.uv_layers[0].active_render = True
    field(mesh, "表面类别", colors[:, 3])
    glass_faces = np.isin(colors[tri[:,0],3], tuple(OPTICAL))
    if glass_faces.all():
        mesh.materials.append(shader(None, True))
    else:
        mesh.materials.append(shader(None))
        if glass_faces.any():
            mesh.materials.append(shader(None, True))
            mesh.polygons.foreach_set("material_index", glass_faces.astype(np.int32))
    if PICTURES:
        # 同一三角面的三个顶点指向同一个色块，避免在邻近颜色间串色。
        value = np.rint(np.clip(srgb[tri].mean(axis=1),0,1)*31).astype(np.int32)
        ix = value[:,0] + 32*value[:,1] + 1024*value[:,2]
        uv = np.empty((len(tri),3,2),np.float32)
        uv[:,:,0] = (((ix % 256)+.5)/256)[:,None]
        uv[:,:,1] = (((ix // 256)+.5)/128)[:,None]
        layer = mesh.uv_layers.new(name="工作台预览色")
        layer.data.foreach_set("uv",uv.ravel())
        mesh.uv_layers.active_index = len(mesh.uv_layers)-1
        layer.active_render = True


def pack_images(folder, photos):
    """只嵌入清单中实际出现的附件，保留原始 PNG 字节和可编辑的图集。"""
    for stem, rec in photos.items():
        path = folder / rec["path"]
        if (path.is_symlink() or path.resolve().parent != folder.resolve() / "images"
                or path.stat().st_size != rec["bytes"]):
            raise ValueError("附件 PNG 路径或大小不符 "+stem)
        image = bpy.data.images.load(str(path.resolve()), check_existing=False)
        if tuple(image.size) != (rec["width"], rec["height"]) or image.file_format != "PNG":
            raise ValueError("附件 PNG 解码尺寸不符 "+stem)
        image.name = "原图 · "+stem
        image["原图"] = stem
        image.alpha_mode = "STRAIGHT"
        image.colorspace_settings.name = "sRGB"
        # 打包记录与图像本身都用相对名，解包时不会指向制作机上的临时目录。
        image.filepath_raw = "//"+rec["path"]
        raw = path.read_bytes()
        image.pack(data=raw, data_len=len(raw))
        if not image.packed_file or image.packed_file.data != raw:
            raise ValueError("原图嵌入有误 "+stem)
        PICTURES[stem] = image


def cel_uv(coords, crop):
    # Metal 以左上为图集原点，网格与 Blender 以左下为原点。
    u0,v0,u1,v1 = crop
    return coords * np.array((u1-u0,v1-v0),np.float32) + np.array((u0,1-v1),np.float32)


def cel_shader(stem, item):
    power, mode, opacity = float(item[16]), int(item[17]), float(item[18])
    crop = tuple(float(v) for v in item[20:24])
    key = (stem, power, mode, opacity, crop)
    if key in CEL_SHADERS:
        return CEL_SHADERS[key]
    image = PICTURES[stem]
    mat = bpy.data.materials.new(CEL_STYLES[mode]+" · "+stem)
    mat.use_nodes = True
    mat["原图"],mat["亮度"],mat["图层模式"],mat["透明度"] = stem,power,mode,opacity
    mat["取景范围"] = list(crop)
    # 屏幕光晕和半透明贴膜要平滑透出底层，不能让低采样预览将边缘打散成噪点。
    mat.blend_method = "BLEND"
    mat.shadow_method = "NONE"
    mat.diffuse_color = (.16,.22,.29,opacity)
    graph = mat.node_tree
    graph.nodes.clear()
    def node(kind, x, y, label):
        n = graph.nodes.new(kind)
        n.location = (x,y)
        n.label = label
        return n
    link = graph.links.new
    uv = node("ShaderNodeUVMap",-1270,160,"每实例取景")
    uv.uv_map = CEL_UV
    vector = uv.outputs["UV"]
    # 保留精确的裁切边界。在着色时约束到边内半个像素，与影片里的图集采样等价。
    if crop != (0,0,1,1):
        u0,v0,u1,v1 = crop
        dx,dy = min(.53/image.size[0],(u1-u0)/2),min(.53/image.size[1],(v1-v0)/2)
        for op, corner, x in (("MAXIMUM",(u0+dx,1-v1+dy,0),-1070),
                              ("MINIMUM",(u1-dx,1-v0-dy,0),-860)):
            clamp = node("ShaderNodeVectorMath",x,160,"取景边缘防串色")
            clamp.operation = op
            link(vector,clamp.inputs[0])
            clamp.inputs[1].default_value = corner
            vector = clamp.outputs[0]
    tex = node("ShaderNodeTexImage",-631,160,stem)
    tex.image = image
    tex.extension = "EXTEND"
    tex.interpolation = "Linear"
    link(vector,tex.inputs["Vector"])
    alpha = node("ShaderNodeMath",-317,-170,"原图透明度 × 实例透明度")
    alpha.operation = "MULTIPLY"
    alpha.inputs[1].default_value = opacity
    link(tex.outputs["Alpha"],alpha.inputs[0])
    transparent = node("ShaderNodeBsdfTransparent",-81,-180,"透明区域")
    if mode in (1,2):
        color = node("ShaderNodeVectorMath",-314,216,"照片亮度")
        color.operation = "SCALE"
        color.inputs["Scale"].default_value = power
        link(tex.outputs["Color"],color.inputs[0])
        surface = node("ShaderNodeBsdfPrincipled",-82,380,CEL_STYLES[mode])
        link(color.outputs[0],surface.inputs["Base Color"])
        surface.inputs["Roughness"].default_value = .57 if mode==1 else .265
        surface.inputs["Specular"].default_value = .19 if mode==1 else .39
        surface.inputs["Emission Strength"].default_value = .08 if mode==1 else .21
        link(color.outputs[0],surface.inputs["Emission"])
    else:
        surface = node("ShaderNodeEmission",-82,220,"自发光原画")
        surface.inputs["Strength"].default_value = power
        link(tex.outputs["Color"],surface.inputs["Color"])
    mix = node("ShaderNodeMixShader",253,80,"保留透明背景")
    link(alpha.outputs[0],mix.inputs[0])
    link(transparent.outputs[0],mix.inputs[1])
    link(surface.outputs[0],mix.inputs[2])
    out = node("ShaderNodeOutputMaterial",500,80,"图层")
    link(mix.outputs[0],out.inputs["Surface"])
    graph.nodes.active = tex
    CEL_SHADERS[key] = mat
    return mat


def make_mesh(name, vertices, faces, cel=None):
    # Blender 用绕序决定朝向。原数据以法线为准，只翻转与给定法线相反的面。
    xyz = np.ascontiguousarray(vertices[:, :3])
    normals = np.ascontiguousarray(vertices[:, 4:7])
    tri = np.array(faces, np.int32, copy=True, order="C")
    a, b, d = tri.T
    edge = np.cross(xyz[b]-xyz[a], xyz[d]-xyz[a])
    flip = np.einsum("ij,ij->i", edge, normals[a]+normals[b]+normals[d]) < 0
    tri[flip] = tri[flip, ::-1]
    mesh = bpy.data.meshes.new(name)
    mesh.vertices.add(len(xyz))
    mesh.vertices.foreach_set("co", xyz.ravel())
    mesh.loops.add(tri.size)
    mesh.loops.foreach_set("vertex_index", tri.ravel())
    mesh.polygons.add(len(tri))
    mesh.polygons.foreach_set("loop_start", np.arange(0, tri.size, 3, dtype=np.int32))
    mesh.polygons.foreach_set("loop_total", np.full(len(tri), 3, np.int32))
    mesh.polygons.foreach_set("use_smooth", np.ones(len(tri), np.bool_))
    mesh.update(calc_edges=True)
    mesh.use_auto_smooth = True
    mesh.normals_split_custom_set_from_vertices(normals.tolist())
    uv = np.ascontiguousarray(vertices[:, (3, 7)])
    mesh.uv_layers.new(name="原始坐标").data.foreach_set("uv", uv[tri.ravel()].ravel())
    if np.any(vertices[:, 15]):
        field(mesh, "着色参数", vertices[:, 15])
    if cel is None:
        swatches(mesh, vertices, tri)
    else:
        stem,item = cel
        coords = cel_uv(uv,item[20:24])
        layer = mesh.uv_layers.new(name=CEL_UV)
        layer.data.foreach_set("uv",coords[tri.ravel()].ravel())
        mesh.uv_layers.active_index = len(mesh.uv_layers)-1
        layer.active_render = True
        mesh.materials.append(cel_shader(stem,item))
    return mesh


def baked(verts, tris, items):
    # 仅对大量重复单元分批展开；源网格和每列实例参数仍保存在 .blend 中。
    n, k = len(verts), len(items)
    xf = affine(items)
    out = np.broadcast_to(verts, (k, n, 16)).copy()
    out[:, :, :3] = np.einsum("nj,kij->kni",verts[:, :3],xf[:, :3, :3]) + xf[:, None, :3, 3]
    a,b,c = xf[:, :3, 0],xf[:, :3, 1],xf[:, :3, 2]
    cofactor = np.stack((np.cross(b,c),np.cross(c,a),np.cross(a,b)), axis=1)
    sign = np.where(np.einsum("ij,ij->i",cofactor[:,0],a)<0,-1,1)
    normals = np.einsum("nj,kji->kni",verts[:, 4:7],cofactor)
    out[:, :, 4:7] = normals * sign[:, None, None] / np.maximum(np.linalg.norm(normals,axis=2,keepdims=True), 1e-24)
    out[:, :, 8:11] *= items[:, None, 16:19]
    out[:, :, 14] *= items[:, None, 19]
    faces = tris + np.arange(k,dtype=np.int32)[:,None,None]*n
    return out.reshape(-1,16), faces.reshape(-1,3)


def objects(data, r, collection, root, key):
    vertices, tris, items = arrays(data, r)
    stem = r["name"][len(CEL_PREFIX):] if r["name"].startswith(CEL_PREFIX) else None
    source = make_mesh(key, vertices, tris) if stem is None else None
    variants = {tuple(ONE):source} if stem is None else {}
    # 仅高重复、面数适中的组做合批。稀疏或体量大的物体使用共享网格。
    optical = bool(np.isin(vertices[tris[:,0],11], tuple(OPTICAL)).any())
    separate = stem is not None or optical or r["name"] in MOTION or r["name"].startswith(("刻字 ", "d31_top_", "d31_low_", "rp37_hand"))
    batch = not separate and (len(items)>64 or len(np.unique(items[:, 16:20],axis=0))>12) and len(tris)*len(items)<380000
    stride = max(1,min(512,90000//len(tris))) if batch else 1
    bounds = []
    for start in range(0, len(items), stride):
        group = items[start:start+stride]
        mat = None
        if batch:
            v,f = baked(vertices, tris, group)
            mesh = make_mesh(key+" · 组合", v, f)
            points = v[:, :3]
        else:
            tint = tuple(group[0,16:24 if stem else 20])
            if stem and tint not in variants:
                variants[tint] = make_mesh(key,vertices,tris,(stem,group[0]))
            elif tint not in variants:
                v = vertices.copy()
                v[:, 8:11] *= group[0,16:19]
                v[:, 14] *= group[0,19]
                variants[tint] = make_mesh(key+" · 染色", v, tris)
            mesh = variants[tint]
            mat = affine(group)[0]
            points = np.einsum("nj,ij->ni",vertices[:, :3],mat[:3,:3]) + mat[:3,3]
        bounds.extend((points.min(axis=0),points.max(axis=0)))
        obj = bpy.data.objects.new(key,mesh)
        collection.objects.link(obj)
        obj.parent = root
        if mat is not None:
            # matrix_basis 的旋转、缩放分解会丢剪切，完整仿射存入父级逆矩阵。
            obj.matrix_parent_inverse = Matrix(mat.tolist())
        obj["原件"] = r["name"]
        obj["原网格"] = mesh if stem else source
        if stem:
            obj["原图"] = stem
            obj["取景范围"] = group[0,20:24].tolist()
        obj["实例起点"] = start
        obj["实例数"] = len(group)
        obj["实例列"] = group.ravel().tolist()
        obj["已合批"] = int(batch)
        obj["光学件"] = int(optical)
        obj["可动件"] = int(r["name"] in MOTION)
    return bounds


def rig(scene,name,kind,position,target,strength=0,color=(1,1,1)):
    source = bpy.data.cameras.new(name) if kind=="CAMERA" else bpy.data.lights.new(name,kind)
    obj = bpy.data.objects.new(name,source)
    scene.collection.objects.link(obj)
    obj.location = position
    obj.rotation_euler = (Vector(target)-Vector(position)).to_track_quat("-Z","Y").to_euler()
    if kind=="CAMERA":
        source.type = "ORTHO"
        source.ortho_scale = strength
        source.clip_end = 400
        source.display_size = .1
    else:
        source.energy = strength
        source.color = color
        source.angle = math.radians(15)
    return obj


def make_album(data,assets,folder,photos):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    pack_images(folder,photos)
    scene = bpy.context.scene
    scene.name = "Amadeus · 可编辑物件册"
    scene.render.threads_mode = "FIXED"
    scene.render.threads = 1
    scene.render.engine = "BLENDER_EEVEE"
    scene.render.resolution_x,scene.render.resolution_y = 1920,1080
    scene.render.resolution_percentage = 100
    scene.world = bpy.data.worlds.new("灰蓝摄影棚")
    scene.world.color = (.085,.112,.141)
    scene.eevee.use_gtao = True
    scene.eevee.gtao_distance = .18
    scene.eevee.use_bloom = True
    scene.eevee.bloom_intensity = .027
    scene.eevee.bloom_threshold = 1.2
    scene.view_settings.view_transform = "Filmic"
    ncols = min(7,math.ceil(math.sqrt(len(assets)*1.4)))
    nrows = math.ceil(len(assets)/ncols)
    full = max(ncols*8.8,nrows*6.39*16/9)*1.05
    overview = rig(scene,"00 · 总览","CAMERA",(0,-72,0),(0,0,0),full)
    rig(scene,"柔光 · 左上","SUN",(-12,-17,26),(0,0,0),2.6,(1,.951,.865))
    rig(scene,"补光 · 右侧","SUN",(20,-8,2),(0,0,0),1.7,(.64,.78,1))
    rig(scene,"轮廓光","SUN",(6,15,24),(0,0,0),3.2,(.84,.94,1))
    labels = bpy.data.collections.new("索引 · 编号")
    scene.collection.children.link(labels)
    caption = shader((.468,.738,.789,0,.42,.09,.38))
    guide = bpy.data.texts.new("读我 · 模型册")
    guide.write("Amadeus  /  长版物件册\n\n第 1 帧为总览。使用时间线标记切换单件相机。\n"
                "大纲视图按编号展开物件，根空物体控制整组位置。选择零件后按小键盘句号居中。\n"
                "工作台展示近似预览色。Eevee 和 Cycles 使用原始线性颜色、粗糙度、金属度和自发光。\n"
                "单件姿态是布置时的快照。天空与引力透镜只保留示意实体，影片的光学着色在 Metal 中计算。\n"
                "玻璃和可动件可独立编辑，铭牌为本机系统字体轮廓。32 组看列车，37 组看光钟。33 组看街区，38 组看年月轮。\n"
                "30 组并列实验席与纪念夹，35 组上下两窗分别为首条会话写入前后。\n"
                "大量同类单元合批显示。网格物体自定义属性保存原网格、原件名及每实例 24 个浮点数，"
                "依次是 4 列变换、颜色和发光倍率、额外着色参数。单件矩阵存于父级逆矩阵以保留剪切。\n\n")
    if photos:
        guide.write(f"本册内嵌 {len(photos)} 张使用过的原图。在大纲视图搜索 ~cel# 即可选中独立图层。\n"
                    "图像取景 UV 对应本次画面。原始坐标保留整张平面的基础 UV。"
                    "物体属性中的取景范围以 PNG 左上为原点。\n"
                    "要看透明边缘、纸面受光及屏幕自发光，请切到材质预览或渲染视图。"
                    "内置工作台色表仅用于复杂网格的快速预览。\n\n")
    scene.timeline_markers.new("00 · 总览",frame=1).camera = overview
    for j,asset in enumerate(assets):
        aid = asset["id"]
        title = f"{aid:02d} · {asset['name']}"
        print("转换",title,flush=True)
        group = bpy.data.collections.new(title)
        scene.collection.children.link(group)
        root = bpy.data.objects.new(title,None)
        root.empty_display_size = .111
        root["物件编号"] = aid
        group.objects.link(root)
        bounds = []
        for k,rec in enumerate(asset["meshes"]):
            key = f"{aid:02d}.{k+1:03d} {rec['name']}"
            bounds.extend(objects(data,rec,group,root,key))
        lo,hi = np.min(bounds,0),np.max(bounds,0)
        center = (lo+hi)*.5
        # 以外包盒八角决定总览间距。城市按俯视陈列，示意物件保留原始投影方向。
        rotation = AXIS
        if aid==9:
            rotation = Matrix.Rotation(.591,4,"X") @ Matrix.Rotation(-.207,4,"Z") @ AXIS
        elif aid in {4, 6, 7, 8, 10, 13, 14, 15, 20, 21, 23, 26, 27, 29, 31, 32, 33, 34, 36, 38, 39, 40, 42}:
            pitch = {26:.09,27:.329,29:.389,31:.411,32:.334,33:.52,34:.276,36:.28,39:.346}.get(aid,.213)
            yaw = {6:1.23,20:.656,23:1.034,26:.083,31:.371,32:-.34,36:.37,38:.362,39:.794}.get(aid,-.263)
            rotation = Matrix.Rotation(pitch,4,"X") @ Matrix.Rotation(yaw,4,"Z") @ AXIS
        extent = np.einsum("ij,j->i",abs(np.array(rotation)[:3,:3]),hi-lo)
        scale = 1/max(extent[0]/7.16,extent[1]/8.6,extent[2]/5.32,1e-10)
        x = (j%ncols-(ncols-1)*.5)*8.8
        z = ((nrows-1)*.5-j//ncols)*6.39
        root.matrix_world = (Matrix.Translation((x,0,z)) @ rotation @ Matrix.Scale(scale,4)
                             @ Matrix.Translation(-Vector(center)))
        root["源包围盒"] = np.r_[lo,hi].tolist()
        curve = bpy.data.curves.new(title,"FONT")
        curve.body = f"{aid:02d}"
        curve.size = .429
        curve.align_x = "CENTER"
        curve.align_y = "CENTER"
        curve.materials.append(caption)
        label = bpy.data.objects.new("编号 "+title,curve)
        labels.objects.link(label)
        # 正交总览相机在 -72，单件相机在 -17。数字只出现在总览前景。
        label.location = (x-3.939,-24,z+2.506)
        label.rotation_euler.x = math.pi/2
        camera = rig(scene,"预览 "+title,"CAMERA",(x,-17,z),(x,0,z),
                     max(extent[0],extent[2]*16/9)*scale*1.08)
        frame = (j+1)*10
        guide.write(f"第 {frame:3d} 帧     {title}\n")
        scene.timeline_markers.new(title,frame=frame).camera = camera
    scene.frame_start,scene.frame_end=1,len(assets)*10
    scene.camera=overview
    scene.frame_set(1)
    for scr in bpy.data.screens:
        for area in scr.areas:
            if area.type!="VIEW_3D":
                continue
            space=area.spaces.active
            space.shading.type="SOLID"
            space.shading.color_type="TEXTURE" if photos else "VERTEX"
            space.shading.light="STUDIO"
            space.shading.studio_light="paint.sl"
            space.shading.show_cavity=True
            space.shading.cavity_type="WORLD"
            space.shading.background_type="VIEWPORT"
            space.shading.background_color=(.019,.026,.037)
            space.overlay.show_overlays=False
            space.clip_start=.001
            space.clip_end=400
            space.camera=overview
            view=space.region_3d
            view.view_perspective="CAMERA"
            view.view_camera_zoom=9
    scene["模型数量"] = len(assets)
    scene["打包原图"] = len(photos)
    bpy.context.view_layer.update()


def check_picture(obj, vertices, rec, item, packed):
    stem = rec["name"][len(CEL_PREFIX):]
    mesh = obj.data
    if (obj["已合批"] or obj.get("原图")!=stem or obj["实例数"]!=1
            or mesh.uv_layers.active.name!=CEL_UV or not mesh.uv_layers[CEL_UV].active_render):
        raise ValueError("附件原图或取景通道缺失 "+obj.name)
    np.testing.assert_array_equal(np.array(obj["取景范围"],np.float32), item[20:24])
    ids = np.empty(len(mesh.loops),np.int32)
    uv = np.empty((len(mesh.loops),2),np.float32)
    mesh.loops.foreach_get("vertex_index",ids)
    mesh.uv_layers[CEL_UV].data.foreach_get("uv",uv.ravel())
    u0,v0,u1,v1 = item[20:24]
    expected = np.column_stack(((1-vertices[ids,3])*u0+vertices[ids,3]*u1,
                                1-(1-vertices[ids,7])*v1-vertices[ids,7]*v0))
    np.testing.assert_allclose(uv,expected,atol=2e-7,rtol=0)
    mat = mesh.materials[0]
    if (not mat.use_nodes or mat.get("原图")!=stem or mat.blend_method!="BLEND"
            or mat.shadow_method!="NONE" or mat["图层模式"]!=int(item[17])):
        raise ValueError("图片材质或透明度类型丢失 "+obj.name)
    nodes = mat.node_tree.nodes
    tex = nodes.active
    if tex.type!="TEX_IMAGE" or tex.image!=packed[stem] or not tex.inputs["Vector"].is_linked:
        raise ValueError("原图节点或 UV 连接丢失 "+obj.name)
    alpha = tex.outputs["Alpha"].links[0].to_node
    mix = alpha.outputs[0].links[0].to_node
    if (alpha.operation!="MULTIPLY" or mix.type!="MIX_SHADER"
            or mix.inputs[1].links[0].from_node.type!="BSDF_TRANSPARENT"
            or mix.outputs[0].links[0].to_node.type!="OUTPUT_MATERIAL"):
        raise ValueError("原图透明通道未参与渲染 "+obj.name)
    texture_target = tex.outputs["Color"].links[0].to_node
    surface = mix.inputs[2].links[0].from_node
    if int(item[17]) in (1,2):
        if (texture_target.operation!="SCALE" or surface.type!="BSDF_PRINCIPLED"
                or surface.inputs["Base Color"].links[0].from_node!=texture_target):
            raise ValueError("纸面材质断开 "+obj.name)
        power = texture_target.inputs["Scale"].default_value
    else:
        if surface.type!="EMISSION" or surface!=texture_target:
            raise ValueError("显示屏自发光未接入 "+obj.name)
        power = surface.inputs["Strength"].default_value
    np.testing.assert_array_equal(np.array([power,alpha.inputs[1].default_value],np.float32),item[[16,18]])


def check_album(data,assets,photos):
    scene=bpy.context.scene
    if scene["模型数量"]!=len(assets) or not scene.camera or scene.frame_current!=1:
        raise ValueError("模型册首页不完整")
    if len(scene.timeline_markers)!=len(assets)+1:
        raise ValueError("单件相机标记缺失")
    if bpy.data.libraries:
        raise ValueError("模型册含外部链接")
    packed = {}
    for image in bpy.data.images:
        if image.get("内置预览色表"):
            if not image.packed_file or tuple(image.size)!=(256,128) or image.filepath:
                raise ValueError("工作台预览色表未内置")
            continue
        if image.source in {"GENERATED","VIEWER"}:
            continue
        stem = image.get("原图")
        if (image.source!="FILE" or stem not in photos or stem in packed or not image.packed_file
                or image.packed_file.size!=photos[stem]["bytes"]
                or image.filepath!="//"+photos[stem]["path"] or len(image.packed_files)!=1
                or image.packed_files[0].filepath!=image.filepath
                or tuple(image.size)!=(photos[stem]["width"],photos[stem]["height"])
                or image.alpha_mode!="STRAIGHT" or image.colorspace_settings.name!="sRGB"):
            raise ValueError("图像未嵌入或属性不符 "+image.name)
        packed[stem] = image
    if set(packed)!=set(photos) or scene.get("打包原图",0)!=len(photos):
        raise ValueError("原图用量与模型包不符")
    totals=[0,0,0]
    layers=0
    for a in assets:
        title=f"{a['id']:02d} · {a['name']}"
        collection=bpy.data.collections[title]
        root=bpy.data.objects[title]
        found={}
        for obj in collection.objects:
            if obj.type=="MESH":
                found.setdefault(obj["原件"],[]).append(obj)
        if set(found)!=set(r["name"] for r in a["meshes"]):
            raise ValueError("网格名称不匹配 "+title)
        if bpy.data.objects["编号 "+title].location.y >= bpy.data.objects["预览 "+title].location.y:
            raise ValueError("总览编号进入独立机位 "+title)
        for rec in a["meshes"]:
            vertices,tri,items=arrays(data,rec)
            count=0
            for obj in sorted(found[rec["name"]],key=lambda o:o["实例起点"]):
                size=obj["实例数"]
                group=items[count:count+size]
                if obj.parent!=root or obj["实例起点"]!=count or len(obj["原网格"].vertices)!=len(vertices):
                    raise ValueError("实例或源网格不完整 "+obj.name)
                np.testing.assert_array_equal(np.asarray(obj["实例列"],np.float32),group.ravel())
                mesh=obj.data
                if obj["光学件"] and (obj["已合批"] or not any(m.get("独立光学件",0) for m in mesh.materials)):
                    raise ValueError("光学原件或透光材质缺失 "+obj.name)
                if obj["可动件"] and obj["已合批"]:
                    raise ValueError("可动零件被合批 "+obj.name)
                if len(mesh.polygons)!=size*len(tri) or not mesh.has_custom_normals or not mesh.materials:
                    raise ValueError("面、法线或材质不完整 "+obj.name)
                if not obj["已合批"]:
                    np.testing.assert_allclose(np.array(obj.matrix_parent_inverse),affine(group)[0],rtol=0,atol=1e-6)
                if rec["name"].startswith(CEL_PREFIX):
                    check_picture(obj,vertices,rec,group[0],packed)
                    layers+=1
                # 回读实际顶点，逐实例验证局部仿射与模型册摆放后的世界坐标。
                xyz=np.empty((len(mesh.vertices),3),np.float32)
                mesh.vertices.foreach_get("co",xyz.ravel())
                world=np.asarray(obj.matrix_world)
                current=np.einsum("nj,ij->ni",xyz,world[:3,:3])+world[:3,3]
                target=np.einsum("ij,kjl->kil",np.asarray(root.matrix_world),affine(group))
                expected=np.einsum("nj,kij->kni",vertices[:,:3],target[:,:3,:3])+target[:,None,:3,3]
                if not np.isfinite(current).all() or not np.isfinite(expected).all():
                    raise ValueError("位置变换产生非有限数值 "+obj.name)
                np.testing.assert_allclose(current,expected.reshape(-1,3),rtol=2e-6,atol=1e-5)
                count+=size
                totals[0]+=1
                totals[1]+=size
                totals[2]+=len(mesh.polygons)
            if count!=len(items):
                raise ValueError("实例数量不符 "+rec["name"])
    print(f"回读通过，{len(assets)} 组，{totals[0]} 个网格物体，{totals[1]} 个原始实例，{totals[2]} 个三角面，"
          f"{len(packed)} 张内嵌原图，{layers} 个独立图层")


def preview(folder, assets, ids, mode):
    folder.mkdir(parents=True, exist_ok=True)
    scene = bpy.context.scene
    scene.render.resolution_percentage = 40
    scene.render.image_settings.file_format = "PNG"
    scene.display.shading.light = "STUDIO"
    scene.display.shading.color_type = "TEXTURE" if scene.get("打包原图") else "VERTEX"
    scene.display.shading.show_cavity = True
    scene.display.shading.show_specular_highlight = True
    for aid in [int(v) for v in ids.split(",")]:
        item = next(i for i,a in enumerate(assets) if a["id"] == aid)
        cel = any(r["name"].startswith(CEL_PREFIX) for r in assets[item]["meshes"])
        eevee = mode=="eevee" or (mode=="auto" and cel)
        scene.render.engine = "BLENDER_EEVEE" if eevee else "BLENDER_WORKBENCH"
        scene.eevee.taa_render_samples = 4
        for a in assets:
            bpy.data.collections[f"{a['id']:02d} · {a['name']}"].hide_render = a["id"]!=aid
        scene.frame_set(10*(item+1))
        expected = f"预览 {aid:02d} · {assets[item]['name']}"
        if scene.camera.name!=expected:
            raise ValueError("相机未对准 "+expected)
        path = folder/f"album_{aid:02d}.png"
        if path.exists():
            raise FileExistsError(path)
        scene.render.filepath = str(path.resolve())
        bpy.ops.render.render(write_still=True)


def main():
    start=monotonic()
    args=parse()
    data,assets,photos=catalog(args)
    out=args.file.resolve()
    if args.check:
        bpy.ops.wm.open_mainfile(filepath=str(out),load_ui=False,use_scripts=False)
        check_album(data,assets,photos)
        if args.preview:
            preview(args.preview,assets,args.ids,args.preview_mode)
    else:
        if out.exists():
            raise FileExistsError("请保留已有版本并另选文件 "+str(out))
        make_album(data,assets,args.folder,photos)
        out.parent.mkdir(exist_ok=True,parents=True)
        result=bpy.ops.wm.save_as_mainfile(filepath=str(out),compress=True)
        if "FINISHED" not in result:
            raise RuntimeError("保存模型册失败")
    print(f"耗时 {monotonic()-start:.2f} 秒")


if __name__=="__main__":
    main()
