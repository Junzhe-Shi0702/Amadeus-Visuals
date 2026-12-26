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
        byId('load-note').hidden = false;
        byId('load-note').textContent = '这一帧还没载入，点慢放或拖动可以重试。';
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
    for (const figure of all('.scope,.cross-study')) visible.observe(figure);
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
  document.documentElement.classList.add('js');
  reading();
})();
