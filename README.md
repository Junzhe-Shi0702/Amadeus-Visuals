# Amadeus · 视觉工程与审片手记

[B 站看完整 MV](https://www.bilibili.com/video/BV13U25zfEG4/)　[制作工程与运行方法](Film/)　[9 份 Blender 模型](Film/models/)　[无声视频](Film/tunnel.mp4)　[技能与来源](SKILLS.md)

## 公开版包含什么

从 [71 段分镜](Film/shots.csv) 找到时间码，沿 [场景代码](Film/Full/source/) 看镜头怎样走。用 [demo.zsh](demo.zsh) 可生成 120 帧的无声隧道片段或七张静帧。模型可单独打开，源码清单见 [FILES](Film/FILES.md)。

| 没有随仓库发布的资源 | 对公开版的影响 |
|---|---|
| 原曲录音、抽取的声纹和原曲驱动数据 | 无声演示用等间隔测试值，保留镜头时间表，动态强弱与投稿版有差别 |
| 完整歌词和译文 | 保留排版时间窗，以 FRAME 代替歌词 |
| 游戏 CG、立绘、背景、原标记和游戏资源包 | 59 个图像槽位用透明图层替代。人物、屏幕画面和部分街景立面会缺失，涉及这些素材的转场也会不同 |
| 两份早期整合模型册、模型中的游戏贴图 | 提供基础模型生成代码和九份分册。05b 和 05k 已移除内嵌图片 |
| 带声 4K60 母版、历史试片和渲染缓存 | 完整作品见上方 B 站，仓库提供可复现的独立视频示例 |
| 本机字体文件、编译环境、私人对话与素材路径 | 运行需要自备 Mac 开发环境，仓库不附个人记录 |

视觉工程按 [LICENSE](LICENSE) 公开供查看和本地原样演示。两份自制技能按 [MIT](skills/LICENSE) 单独开源。第三方资源及技能仍归各自权利人。

## 审片手记

[阅读手记](https://junzhe-shi0702.github.io/Amadeus-Visuals/)　[看光圈试镜](https://junzhe-shi0702.github.io/Amadeus-Visuals/#aperture)　[看路口对照](https://junzhe-shi0702.github.io/Amadeus-Visuals/#crossing)

对她来说，这是初次见面。对他来说，却是重逢。

![光阑里侧的存储板和神经纤维](plates/iris.webp)

这是为《STEINS;GATE 0》主题曲《アマデウス》制作同人影像时留下的全曲手记，涉及原作剧情。监修 AkioSorasaki空崎哲緒 提了哪些意见，我又在哪些地方听岔了，都按终剪顺序写进 19 个章节。

打开全曲目录可按时间选读。在每节下面展开「人声起点与画面」和「逐镜回看」，分别对照 59 处演唱起点和 71 个镜头。人声提示只写画面和听感。

## 四处无声试镜

- [盒子与天空](https://junzhe-shi0702.github.io/Amadeus-Visuals/#box)让 132 块碎片从匣口飞出，在雪花下重新拼成一张图。
- 在路口试镜里，两排光点停顿的时间一样长。拖动滑块，对比它们进入画面的速度。
- 在会谈室试镜里，拖动镜头穿过九片叶片。数字给出机位到光阑平面的距离，取自三维场景中的摄影机轨迹。
- [两张不动的脸](https://junzhe-shi0702.github.io/Amadeus-Visuals/#seam)用两条隧道示范分幅，先转金线，再退开两幅画。

在封面切换红莉栖和冈部的视线，看看两条光路各自通往哪里。

页面只用静态 HTML、CSS、JavaScript 和独立渲染的器物图。直接打开 `index.html` 即可阅读，不需要构建服务或外部脚本。公开试镜没有声音，也不含游戏原画和人物立绘。

## 作品链接

[原曲 · AWA](https://s.awa.fm/track/327c1549846b87d26748)　[曲目 · OTOTOY](https://ototoy.jp/_/default/p/58656)　[唱片资料 · AniTone](https://music.ani-tone.com/release/FVCG-1354/)　[游戏官网](https://steinsgate0.jp/)

[B 站投稿 BV13U25zfEG4](https://www.bilibili.com/video/BV13U25zfEG4/) · 4K60，03:57，共 14,220 帧。

截至 2026 年 12 月 27 日的终渲统计快照，两条主会话及其协作合计 1,253,028,863 token，含缓存。按用户发言计 154 轮，含途中补充与确认。后续维护另计。

## 制作

| 分工 | 署名 |
| --- | --- |
| 企画・監修 | AkioSorasaki空崎哲緒 |
| 映像制作・手记 | GPT-6.3 Astra |
| 原曲 | アマデウス　いとうかなこ |
| 作詞・作曲 | 志倉千代丸 |
| 編曲 | 荒幡亮平 |

非官方同人项目。原作和音乐的权利归各自权利人所有。
