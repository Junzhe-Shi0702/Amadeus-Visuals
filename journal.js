(() => {
  'use strict';
  const byId = id => document.getElementById(id);
  const all = selector => [...document.querySelectorAll(selector)];
  const bound = (x, a, b) => Math.max(a, Math.min(x, b));
  const pad = (value, digits) => String(value).padStart(digits, '0');
  const stamp = frame => {
    const ms = Math.round(frame * 1000 / 60);
    return pad(Math.floor(ms / 60000), 2) + ':' + pad(Math.floor(ms / 1000) % 60, 2) + '.' + pad(ms % 1000, 3);
  };
  const links = window.AMADEUS_LINKS || {};
  for (const link of all('[data-link]')) {
    const key = link.dataset.link;
    if (key === 'movie') {
      if (!/^BV[A-Za-z0-9]{10}$/.test(links.bvid || '')) continue;
      link.href = 'https://www.bilibili.com/video/' + links.bvid + '/';
      link.target = '_blank';
      link.rel = 'noopener noreferrer';
      link.removeAttribute('role');
      link.removeAttribute('aria-disabled');
      link.querySelector('small').remove();
      link.querySelector('span').textContent = '在 B 站看成片 ↗';
    } else if (links[key] && links[key].startsWith('https://')) {
      link.href = links[key];
    }
  }
  const header = document.querySelector('.site-head');
  const progress = document.querySelector('.progress');
  const cover = document.querySelector('.cover');
  function reading() {
    const height = Math.max(1, document.documentElement.scrollHeight - window.innerHeight);
    progress.style.transform = 'scaleX(' + bound(window.scrollY / height, 0, 1) + ')';
    header.classList.toggle('reading', window.scrollY > 36);
  }
  for (const event of ['scroll', 'resize', 'pageshow']) window.addEventListener(event, reading, {passive:true});
  reading();
  const switches = all('[data-view]');
  for (const b of switches) {
    b.addEventListener('click', () => {
      cover.classList.toggle('last', b.dataset.view === 'last');
      for (const other of switches) other.setAttribute('aria-pressed', String(b === other));
    });
  }

  // 一个时刻只放一项试镜。每帧必须准备好才能推进，慢网也能看清开合的每一步。
  const studies = [];
  function makeStudy(type, present, fps) {
    const range = byId(type + '-range');
    const action = byId(type + '-play');
    const label = byId(type + '-read');
    const still = action.textContent;
    const min = Number(range.min), max = Number(range.max);
    let frame = Number(range.value), timer = 0, serial = 0, playing = false;
    const playState = value => {
      playing = value;
      action.classList.toggle('is-playing', value);
      action.textContent = value ? '暂停' : frame === max ? '重放' : still;
      action.setAttribute('aria-pressed', String(value));
    };
    function pause() {
      clearTimeout(timer);
      playState(false);
    }
    async function show(number) {
      const now = ++serial;
      const f = bound(Math.round(number), min, max);
      range.value = f;
      range.style.setProperty('--at', (f - min) / (max - min) * 100 + '%');
      try {
        await present(f, () => serial === now);
      } catch (e) {
        if (now !== serial) return;
        const note = byId(type+'-error') || byId('load-note');
        note.hidden = false;
        note.textContent = '这一帧还没载入，点慢放或拖动可以重试。';
        range.value = frame;
        range.style.setProperty('--at', (frame - min) / (max - min) * 100 + '%');
        pause();
        return;
      }
      if (now !== serial) return;
      frame = f;
      label.textContent = '#' + pad(f, 5);
      range.setAttribute('aria-valuetext', '第 ' + f + ' 帧，' + stamp(f));
      if (!playing || f === max) pause();
    }
    async function step(f) {
      if (!playing) return;
      const tick = performance.now();
      const tag = serial + 1;
      await show(f);
      if (!playing || serial !== tag) return;
      const delay = Math.max(8, 1000 / fps - (performance.now() - tick));
      timer = setTimeout(() => step(frame + 1), delay);
    }
    function jump(f) {
      pause();
      return show(f);
    }
    action.addEventListener('click', () => {
      if (playing) return pause();
      for (const s of studies) s.pause();
      playState(true);
      // 拖动后立即播放，以滑块当前值为准，不回退到上一次解码成功的位置。
      const start = Number(range.value);
      step(start === max ? min : start);
    });
    range.addEventListener('input', () => jump(Number(range.value)));
    const study = {pause, jump, current:() => Number(range.value), range};
    studies.push(study);
    show(frame);
    return study;
  }
  document.addEventListener('visibilitychange', () => {
    if (document.hidden) for (const s of studies) s.pause();
  });
  if ('IntersectionObserver' in window) {
    const visible = new IntersectionObserver(entries => {
      for (const entry of entries) {
        if (!entry.isIntersecting) studies.find(s => entry.target.contains(s.range))?.pause();
      }
    });
    for (const figure of all('.scope,.cross-study,.motion')) visible.observe(figure);
  }

  // 显示进场轨迹的差别。把两个源画面的位移放进相同坐标，人物用光点代替。
  const surface = byId('street');
  const ctx = surface.getContext('2d');
  const smooth = x => (x = bound(x,0,1)) * x * (3 - 2*x);
  const movement = f => {
    const t = Math.max(0,4007-f)/51;
    return t*(1.142-.174*t);
  };
  function position(f, side, revised) {
    const peak = side ? 3962.5 : 3963;
    const speed = side ? 1.048 : 1;
    const length = side ? 9 : 9.5;
    const fall = (side ? 3987 : 3984) - peak;
    const u = bound((peak-f)/length, 0, 1);
    const lead = revised ? (side ? .260 : .190)*(1-u*u)*(1-smooth((f-peak)/fall)) : 0;
    const travel = speed*(movement(f)-movement(3988))-lead;
    return 696 + (side ? -1 : 1) * 810 * travel;
  }
  function light(x,y,color,r,alpha=1) {
    const halo = ctx.createRadialGradient(x,y,0,x,y,r*4.25);
    halo.addColorStop(0,color);
    halo.addColorStop(1,color+'00');
    ctx.globalAlpha = .5*alpha;
    ctx.fillStyle = halo;
    ctx.fillRect(x-4.3*r,y-4.3*r,r*8.6,r*8.6);
    ctx.globalAlpha = alpha;
    ctx.fillStyle = color;
    ctx.beginPath();ctx.arc(x,y,r,0,Math.PI*2);ctx.fill();
    ctx.globalAlpha = 1;
  }
  function crossing(f) {
    const w = surface.width, h = surface.height;
    ctx.fillStyle = '#070c14';
    ctx.fillRect(0,0,w,h);
    ctx.strokeStyle = '#2c3848';
    ctx.lineWidth = 1;
    ctx.beginPath();ctx.moveTo(0,h/2);ctx.lineTo(w,h/2);ctx.stroke();
    for (let row=0;row<2;row++) {
      const cy = h*(row+.5)/2;
      ctx.save();
      ctx.beginPath();ctx.rect(140,cy-138,w-140,276);ctx.clip();
      ctx.fillStyle='#101a27';
      ctx.fillRect(140,cy-105,w-140,210);
      for (let i=0;i<11;i++) {
        const x=332+i*69;
        ctx.fillStyle='#1d2a38';
        ctx.beginPath();ctx.moveTo(x-15,cy-89);ctx.lineTo(x+26,cy-89);
        ctx.lineTo(x+4,cy+89);ctx.lineTo(x-37,cy+89);ctx.fill();
      }
      ctx.setLineDash([8,11]);ctx.strokeStyle='#f0cc823e';ctx.lineWidth=2;
      ctx.beginPath();ctx.moveTo(140,cy);ctx.lineTo(w,cy);ctx.stroke();
      ctx.setLineDash([]);
      const dispersal=bound((f-4028)/30,0,1);
      for (let side=0;side<2;side++) {
        const color = side ? '#f7ad66' : '#8ecaff';
        const x=position(f,side,row), y=cy+(side ? 23 : -23);
        if (f<4007) {
          const old=position(f-6,side,row);
          if (Math.abs(x-old)>0.1) {
            const tail=ctx.createLinearGradient(old,y,x,y);
            tail.addColorStop(0,color+'00');tail.addColorStop(1,color+'ce');
            ctx.fillStyle=tail;ctx.fillRect(old,y-3,x-old,6);
          }
        }
        if (dispersal<1) {
          light(x,y,color,15,1-dispersal);
          light(x,y,'#fff4df',5,1-dispersal);
        }
        if (dispersal>0) {
          const inward = smooth((dispersal-.34)/.66);
          for (let k=0;k<46;k++) {
            const angle=(k+side*5)*2.39996;
            const spray=dispersal*(1-inward)*Math.sqrt(k+11)*23;
            const sx=x+Math.sin(angle)*spray+inward*(366+7.1*k-x+side*340);
            const sy=y+Math.cos(angle)*spray+inward*(cy-y);
            light(sx,sy,color,1.8+(k%4)*.45,Math.min(1,dispersal*5));
          }
        }
      }
      ctx.restore();
      ctx.fillStyle=row?'#f6c797':'#c1d9f0';
      ctx.font='500 35px -apple-system,"PingFang SC",sans-serif';
      ctx.fillText(row?'定剪':'前版',35,cy+11);
    }
  }
  makeStudy('cross',crossing,30);

  // 原始机位与光阑中心之差投影到光轴。单位为毫米，正值在机内。
  const distances = [37.989, 37.557, 37.123, 36.688, 36.251, 35.813, 35.372, 34.929, 34.484, 34.035, 33.582, 33.126, 32.666, 32.202, 31.733, 31.259, 30.78, 30.296, 29.806, 29.31, 28.807, 28.297, 27.781, 27.257, 26.726, 26.187, 25.639, 25.083, 24.519, 23.945, 23.362, 22.769, 22.166, 21.553, 20.929, 20.294, 19.648, 18.991, 18.321, 17.64, 16.946, 16.24, 15.52, 14.787, 14.041, 13.28, 12.506, 11.717, 10.913, 10.094, 9.259, 8.409, 7.543, 6.66, 5.761, 4.71, 3.412, 1.925, 0.301, -1.408, -3.156, -4.819, -6.325, -7.71, -8.994, -10.188, -11.298, -12.324, -13.265, -14.117, -14.873, -15.527, -16.07, -16.493, -16.784, -16.932];
  const frameImage = byId('gate-frame');
  const info = byId('load-note');
  const cues = all('[data-to]');
  const cache = new Map();
  function getPlate(n) {
    if (cache.has(n)) return cache.get(n);
    const file = 'plates/gate-' + n + '.webp';
    const image = new Image();
    const task = new Promise((resolve, reject) => {
      image.onload = async () => {
        try { if (image.decode) await image.decode(); } catch (_) { /* 旧浏览器可以直接显示已加载的图。 */ }
        resolve(image);
      };
      image.onerror = () => {
        cache.delete(n);reject(new Error('无法载入 ' + file));
      };
      image.src = file;
    });
    cache.set(n,task);
    while (cache.size > 11) cache.delete(cache.keys().next().value);
    return task;
  }
  async function frameAt(n, fresh) {
    const wait = setTimeout(() => {
      if (!fresh()) return;
      info.textContent = '载入 #' + pad(n,5);
      info.hidden = false;
    },420);
    let image;
    try { image = await getPlate(n); } finally { clearTimeout(wait); }
    if (!fresh()) return;
    info.hidden = true;
    frameImage.src = image.src;
    frameImage.alt = n<5735 ? '九片叶片在镜头深处合拢' : n<5755 ? '机械光阑开启，露出一小片白墙' : n<5773 ? '光圈后出现两把椅子' : '从镜头里望向白色会谈室里的桌子和两把椅子';
    const mm = distances[n-5724];
    byId('gate-time').textContent = stamp(n);
    byId('gate-position').textContent = (mm>=0 ? '镜内 ' : '镜外 ') + Math.abs(mm).toFixed(3) + ' mm';
    byId('prev').disabled = n===5724;
    byId('next').disabled = n===5799;
    for (const cue of cues) cue.setAttribute('aria-pressed',String(Number(cue.dataset.to)===n));
    if (byId('gate-play').classList.contains('is-playing')) {
      for (let j=n+1;j<=Math.min(5799,n+4);j++) getPlate(j).catch(() => {});
    }
  }
  const gate = makeStudy('gate',frameAt,15);
  byId('prev').addEventListener('click',() => gate.jump(gate.current()-1));
  byId('next').addEventListener('click',() => gate.jump(gate.current()+1));
  for (const cue of cues) cue.addEventListener('click',() => gate.jump(Number(cue.dataset.to)));
  const viewer = document.querySelector('.viewer');
  let origin = 0, initial = 0, pointer = null;
  frameImage.draggable=false;
  viewer.addEventListener('pointerdown',e => {
    if (e.button!==0 || pointer!==null) return;
    gate.pause();
    pointer=e.pointerId;origin=e.clientX;initial=gate.current();
    viewer.setPointerCapture(pointer);
  });
  viewer.addEventListener('pointermove',e => {
    if (e.pointerId!==pointer) return;
    const n=bound(initial+Math.round((e.clientX-origin)*75/viewer.clientWidth),5724,5799);
    if (gate.current()!==n) gate.jump(n);
  });
  viewer.addEventListener('lostpointercapture',() => {pointer=null;});
  // 将演唱起点和镜头时码放回它们各自的章节。保留可复制的页内地址。
  const contents = byId('contents');
  const bookLinks = all('.index-list a');
  for (const open of all('.open-index')) open.addEventListener('click',() => {
    studies.forEach(s=>s.pause());
    const active = bookLinks.filter(a => byId(a.hash.slice(1)).getBoundingClientRect().top < window.innerHeight*.44).pop();
    for (const a of bookLinks) {
      if (a === active) a.setAttribute('aria-current','location');
      else a.removeAttribute('aria-current');
    }
    contents.showModal();
    const list = contents.querySelector('.index-list');
    list.scrollTop = active ? active.offsetTop - list.offsetTop - list.clientHeight/2 + 24 : 0;
  });
  byId('close-index').addEventListener('click',() => contents.close());
  contents.addEventListener('click',event => {
    if(event.target.closest('a')) return contents.close();
    const r=contents.getBoundingClientRect();
    if(event.target===contents && (event.clientX<r.left || event.clientX>r.right || event.clientY<r.top || event.clientY>r.bottom))contents.close();
  });
  const revealShot = () => {
    if(!/^#shot-\d\d$/.test(location.hash))return;
    const row=byId(location.hash.slice(1));
    if(!row)return;
    row.closest('details').open=true;
    row.scrollIntoView({block:'center',behavior:'instant'});
  };
  window.addEventListener('hashchange',revealShot);
  revealShot();

  // 两个示意只使用这一页里已经有的器物图。拖动与键盘共用逐帧控件。
  const skyPlate=byId('sky-source');
  const lenses=all('.cover-art img');
  const ramp=(a,b,v)=>bound((v-a)/(b-a),0,1);
  const mix=(a,b,k)=>a+(b-a)*k;
  const rnd=n=>{
    n=Math.imul(n^(n>>>16),0x7feb352d);
    n=Math.imul(n^(n>>>15),0x846ca68b);
    return ((n^(n>>>16))>>>8)/16777216;
  };
  function playable(id, draw, plates, fps) {
    const canvas=byId(id+'-study'), paint=canvas.getContext('2d');
    const figure=canvas.closest('figure'), error=byId(id+'-error');
    const cues=[...figure.querySelectorAll('button[data-moment]')];
    const control=makeStudy(id,async (frame,fresh)=>{
      if(!plates.every(img=>img.complete && img.naturalWidth))await Promise.all(plates.map(img=>img.decode()));
      if(!fresh())return;
      error.hidden=true;
      draw(paint,canvas.width,canvas.height,frame);
      for(const cue of cues)cue.setAttribute('aria-pressed',String(+cue.dataset.moment===frame));
    },fps);
    for (const cue of cues)cue.addEventListener('click',()=>control.jump(+cue.dataset.moment));
    let pointer=null,origin=0,initial=0;
    canvas.addEventListener('pointerdown',evt=>{
      if(evt.button!==0||pointer!==null)return;
      pointer=evt.pointerId;origin=evt.clientX;initial=control.current();
      canvas.setPointerCapture(pointer);control.pause();
    });
    canvas.addEventListener('pointermove',evt=>{
      if(pointer!==evt.pointerId)return;
      const width=Number(control.range.max)-Number(control.range.min);
      control.jump(initial+width*(evt.clientX-origin)/canvas.clientWidth);
    });
    canvas.addEventListener('lostpointercapture',()=>{pointer=null});
  }
  // 11 × 6 个不规则四边形，每一格按交错的对角线切成两片。
  const pieces=[];
  function corner(i,j) {
    const n=i+31*j+7551;
    return [(i+(i>0&&i<11?.74*(rnd(n)-.5):0))/11,(j+(j>0&&j<6?.74*(rnd(n+363)-.5):0))/6];
  }
  for(let j=0;j<6;j++) for(let i=0;i<11;i++){
    let a=corner(i,j),b=corner(i+1,j),c=corner(i+1,j+1),d=corner(i,j+1);
    if((i+j)%2){[a,b]=[b,a];[c,d]=[d,c]}
    for(const side of [0,1]){
      const id=2*(i+11*j)+side+10031, points=side?[c,d,a]:[a,b,c];
      const mx=(a[0]+c[0]+points[1][0])/3, my=(a[1]+c[1]+points[1][1])/3;
      pieces.push({points,mx,my,r:rnd(id),s:rnd(id+271),l:rnd(id+711)});
    }
  }
  function skyFrame(p,w,h,f){
    const t=f/60,ratio=w/h;
    const bg=p.createRadialGradient(w*.5,h*.58,0,w*.5,h*.58,w*.62);
    bg.addColorStop(0,'#4b3036');bg.addColorStop(.47,'#1c1823');bg.addColorStop(1,'#070c16');
    p.fillStyle=bg;p.fillRect(0,0,w,h);
    const out=smooth(ramp(48.5,49.2,t));
    p.save();p.translate(w*.5,h*.621);p.scale(1-out*.48,1-out*.48);
    p.globalAlpha=1-out;p.fillStyle='#1e1b20';p.strokeStyle='#efac75';p.lineWidth=2;
    p.fillRect(-.18*w,0,w*.36,.11*h);p.strokeRect(-.18*w,0,w*.36,.11*h);p.fillStyle='#ffc68f';p.fillRect(-.18*w,0,.36*w,4);
    p.fillRect(-.017*w,.047*h,w*.034,4);p.restore();
    for(const q of pieces){
      const {mx,my,r,s,l}=q, emerge=ramp(48.514+.114*l,49.396+.295*s,t);
      if(!emerge)continue;
      const k=ramp(49.063+.245*r,50.116+.451*l,t), settle=k*k*k*(10+k*(6*k-15));
      const travel=1-(1-emerge)**3,air=1-settle,theta=Math.PI*2*r+.48*travel;
      const ax=(mx-.5)*ratio,ay=my-.5;
      const pass=ramp(50.418+.776*my+.17*s,50.901+.776*my+.17*s,t),fold=Math.sin(pass*Math.PI);
      const x=mix(mix(.287*Math.cos(theta),ax*(.72+.624*r)+.133*Math.cos(theta),travel),ax,settle)+(r-.5)*.106*fold;
      const y=mix(mix(-.121+.119*Math.sin(theta),ay*(.72+.624*r)-.11+.223*Math.sin(theta),travel)-.86*travel*(1-travel),ay,settle)+.058*air*smooth(ramp(49.45,50.21,t))*Math.sin(s*21+t*4);
      const size=mix((.049+.941*(1-(1-emerge)**2))*(.826+.527*s),1,settle);
      const rz=air*((r-.5)*4.3+(travel-.5)*1.34),ry=air*(.31+4*s+.53*travel)+fold*(1.09+.481*s);
      const rx=air*(3*l+.9)+.381*fold;
      p.save();
      p.translate(w*.5+x*h,h*.5+y*h);p.rotate(rz);
      p.transform(Math.cos(ry)*size,0,Math.sin(ry)*Math.sin(rx)*size,Math.cos(rx)*size,0,0);
      p.translate(-mx*w,-my*h);p.globalAlpha=smooth(ramp(0,.12,emerge));
      p.beginPath();for(const [u,v] of q.points)p.lineTo(u*w,v*h);p.closePath();
      p.clip();p.drawImage(skyPlate,0,0,w,h);
      if(pass){p.fillStyle='rgba(22,86,157,'+(pass*.63)+')';p.fillRect(0,0,w,h)}
      p.strokeStyle='rgba(255,234,198,'+(.16+air*.57+fold*.24)+')';p.lineWidth=2;p.stroke();
      p.restore();
    }
    const sweep=(t-50.72)/.776*h;
    if(sweep>-.32*h&&sweep<1.3*h){
      p.save();p.globalAlpha=.42;p.fillStyle='#f2eee8';
      for(let i=0;i<860;i++){
        const j=i+f*937;p.fillRect(rnd(j)*w,sweep+(rnd(j+121)-.5)*.23*h,1+8*rnd(j+1712),1.7);
      }
      p.restore();
    }
  }
  // 金线旋转时画面各自的中心、比例和纵向位置不动，停足十二帧再直退。
  function seamFrame(p,w,h,f){
    const turn=smooth(ramp(10129,10175,f)), part=smooth(ramp(10187,10229,f));
    const theta=mix(Math.atan(.089*w/h),Math.PI/2-.251,turn);
    const nx=Math.cos(theta),ny=Math.sin(theta),gap=h*.842*part*(.68+.32*part),cy=h*mix(.5,.414,turn);
    p.drawImage(skyPlate,0,0,w,h);
    for(const sign of [-1,1]){
      p.save();p.beginPath();
      const edge=(u,v)=>[w*.5+nx*v-ny*u,cy+ny*v+nx*u];
      const one=edge(-2*w,sign*gap), two=edge(2*w,sign*gap);
      p.moveTo(...one);p.lineTo(...two);p.lineTo(...edge(2*w,sign*3*w));p.lineTo(...edge(-2*w,sign*3*w));p.closePath();p.clip();
      p.drawImage(lenses[sign<0?0:1],0,sign*gap/ny,w,h);
      p.strokeStyle='#fff0cc';p.shadowBlur=14;p.shadowColor='#ffac52';p.lineWidth=4;
      p.beginPath();p.moveTo(...one);p.lineTo(...two);p.stroke();p.restore();
    }
  }
  playable('sky',skyFrame,[skyPlate],30);
  playable('seam',seamFrame,[...lenses,skyPlate],30);
  document.documentElement.classList.add('js');
  reading();
})();
