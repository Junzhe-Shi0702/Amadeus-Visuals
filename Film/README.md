# 从镜头表到渲染器

[看无声片段](tunnel.mp4) · [打开 71 段镜头表](shots.csv) · [选一份 Blender 模型](models/) · [逐文件索引](FILES.md)

这份工程取自 05n。时间轴从第 0 帧开始，60 fps，末帧 14219。试镜取第 5610 至 5729 帧，沿红莉栖的视线进入三角结构。独立视频为 H.264，640 × 360，无音轨。其他平台可以直接观看这个文件。

## 在 Mac 上运行

使用支持 Metal 的 Mac、Xcode Command Line Tools、Python 3 和含开发头文件的 FFmpeg。测试机为 Apple M4 Pro。默认查找 Apple Silicon Homebrew 的 FFmpeg，其他位置请设置环境变量 `FFMPEG_PREFIX` 指向含 include 和 lib 的目录。日文字体使用 macOS 的 Hiragino 系列。以下命令在仓库根目录执行。

```sh
zsh demo.zsh clip
zsh demo.zsh stills
zsh demo.zsh build
```

三条命令分别输出两秒视频、七张静帧或只构建程序。结果在 Film/Full/review，构建文件在 Film/Full/build。脚本会重新生成测试数据、渲染器头文件和着色器，修改渲染器时请编辑 [基础模板](source/renderer.hpp) 和 [合成脚本](Full/source/compile_sources.py)。

## 找到一个镜头

1. 在 [shots.csv](shots.csv) 找到动作和帧号。[staging.py](Full/source/staging.py) 保存原始分镜，运行它会重写 plan.inc 并生成本地镜头表和 ledger.json，运行演示无需这一步。
2. 从 [main.mm](Full/source/main.mm) 进入 [full.hpp](Full/source/full.hpp) 和 [direct.inc](Full/source/direct.inc)。[共用几何](source/geometry.hpp) 负责网格，[隧道](Full/source/vault_05n.hpp) 和 [会谈室衔接](Full/source/passage_05n.hpp) 提供具体场景。镜头曝光和合成见 [exposure.metal](Full/source/exposure.metal)。
3. 构建后可在 Film/Full 下运行 `build/feature -w 640 -q 0 -n 1 -frames 5620,5744,5760 -out review/iris`。已有同名图片时换一个前缀。视频参数 -from 包含起点，-to 不含终点。

## 模型导出与限制

`zsh demo.zsh album` 使用 [gallery.inc](Full/source/gallery.inc) 的 42 组基础布置和 [album.hpp](Full/source/album.hpp) 导出中间几何。需要另转为 Blender 工程时，在 Film/Full 下用 Blender 2.93 的后台模式运行 [to_blender.py](Full/source/to_blender.py)，在双连字符后传入中间目录和新的 .blend 路径。整册转换未在公开版做全量回归。可直接打开的 9 份模型在 [models](models/)。

[sample.py](Full/sample.py) 只生成周期性的数值输入。原曲、声纹、歌词、人物与背景图均未提供。贴图槽位见 [plates.inc](Full/source/plates.inc)，[texture.inc](Full/source/texture.inc) 用透明像素保留布局，模型导出跳过这些图层。仅将音频或图片放进目录不会恢复投稿版。完整缺件说明见[仓库首页](../README.md)。
