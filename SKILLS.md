# 制作时参考的 Skills

播放演示和打开模型都不要求安装这些技能。这里的链接指向公开来源，版本可能与制作当天不同。第三方技能按各自的许可使用。

## 这支片用到的工作方法

| 阶段 | 技能与来源 | 用在哪里 |
|---|---|---|
| 拆歌 | [GalaXY081501 · analyze-music](https://github.com/GalaXY081501/analyze-music/blob/main/SKILL.md) | 找乐句和动作落点，区分延音与短促的击打 |
| 场面 | [jtydhr88 · sw-scene-craft](https://github.com/jtydhr88/screenwriting-skills/blob/main/plugins/screenwriting/skills/sw-scene-craft/SKILL.md) | 从人物的目标、阻力和道具选择镜头 |
| 动作 | [HyperFrames · motion-doctrine](https://github.com/heygen-com/hyperframes/blob/main/.claude/skills/motion-doctrine/SKILL.md) | 早期的镜头运动参考，后续已停用 |
| 切镜 | [cut-the-curve](https://github.com/heygen-com/hyperframes/blob/main/.claude/skills/cut-the-curve/SKILL.md) 和 [seam-craft](https://github.com/heygen-com/hyperframes/blob/main/.claude/skills/seam-craft/SKILL.md) | 对照切口两侧的速度和遮挡关系。成片以 C++ 和 Metal 实现 |
| 封面 | [OpenAI · imagegen](https://github.com/openai/skills/blob/main/skills/.system/imagegen/SKILL.md) | 投稿封面设计 |
| 进度 | [pstack · ketchup](https://github.com/cursor/plugins/blob/main/pstack/skills/ketchup/SKILL.md) | 跨阶段核对已有工作 |
| 手记 | [anti-defensive-writing](https://github.com/Kiterlin/anti-defensive-writing) 和 [aigc-reduce](https://github.com/xiaofenggan01/aigc-reduce) | 手记文字检查 |
| 发布 | [Hermes Agent · github-repo-management](https://github.com/NousResearch/hermes-agent/blob/4a2198bf5124f0c4d915cb958f141116ae8607f0/skills/github/github-repo-management/SKILL.md) | 仓库和 Pages 配置 |

## 可以带走的两份自制技能

[project-handoff](skills/project-handoff/SKILL.md) 是本地接续方法的通用版。移除了个人路径、项目清单和对私有脚本的依赖。

[bga-shot-review](skills/bga-shot-review/SKILL.md) 是投稿后从审片经验整理出的新技能。可复制任一技能的整个目录到支持 SKILL.md 的工具中，附上 [MIT 许可](skills/LICENSE)。

## 投稿之后的复盘

后来参考了 novahanser 的 [direct-rhythm-pv](https://github.com/novahanser/ai-motion-creation/tree/e418335c85bc606827fe85623ccb0f79e361cc61/skills/direct-rhythm-pv)、[compose-graphic-motion](https://github.com/novahanser/ai-motion-creation/tree/e418335c85bc606827fe85623ccb0f79e361cc61/skills/compose-graphic-motion) 和 [motion-design-judgment](https://github.com/novahanser/ai-motion-creation/tree/e418335c85bc606827fe85623ccb0f79e361cc61/skills/motion-design-judgment)，用于拆解参考片和修订后续流程。它们加入时这支片已经投稿。
