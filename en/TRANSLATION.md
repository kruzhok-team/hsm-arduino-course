# Notes on the English translation

The English version translates the Russian course at commit `cb1e886` (2026-11-27). It
mirrors the layout of the repository root:

```
en/
├── README.md, 00-…08-1-*.md   the chapters, same file names as the Russian ones
├── images/                     the figures (translated where they carry text)
├── diagrams/<N>/*.graphml      the course diagrams with English names
│            *.svg              exported from the graphml (see below)
└── programs/6, programs/7      the programs with English comments and messages
```

## Terminology

The terms follow the English equivalents given by the standards: ПНСТ 984-2024 (section 3)
and ПНСТ 983-2024 (the index of English equivalents).

| Russian | English |
|---|---|
| ПРИМС (программирование расширенных иерархических машин состояний) | HSM (extended hierarchical state machine programming) |
| машина состояний | state machine |
| состояние (простое, составное, дочернее, родительское) | state (simple, composite, child, parent) |
| начальное псевдосостояние / конечное состояние | initial pseudostate / final state |
| псевдосостояние выбора | choice pseudostate |
| переход (внешний, внутренний) | transition (external, internal) |
| событие | event |
| ограждающее условие | guard condition (guard) |
| действие; поведение входа / выхода | action; entry / exit behavior |
| киберфизическая система | cyber-physical system |
| графический язык программирования | visual programming language |
| интегрированная среда разработки | integrated development environment (IDE) |

`entry/`, `exit/`, `else` and the other notation keywords are never translated.

## Conventions

- **Names.** The states, events and actions have the English names of `diagrams/*.graphml`.
  The colour arguments of the pseudo-code mirror the Russian abbreviations: КР, ЖЕЛ, ЗЕЛ →
  `RED`, `YEL`, `GRN`.
- **Cyberiada IDE.** The IDE interface is Russian. The text names a button, a component or a
  method in English and gives the label shown on the screen in parentheses at its first
  mention in each chapter: **Components** (*Компоненты*), `Timer.Timeout`
  (*Таймер.Тайм-аут*).
- **Links.** Russian-language pages and videos are marked "(in Russian)".
- **Spelling.** US English; C/C++ with Latin letters; decimal point; SI units with a space.

## Figures

| Figures | How they were made |
|---|---|
| `diagrams/*/*.svg` | the translated graphml exported with CyberiadaPro |
| `images/*.svg` with text | the labels translated in the SVG |
| diagrams in the IDE screenshots (state headers) | the state names relabelled |
| drawings, charts, schematics, test figures with typed text | the labels relabelled |
| Cyberiada IDE interface screenshots (`cybide-*.png`, `cyberiada-ide.png`), third-party screenshots (`smartlamp-control.png`, `final-test-5.png`) | kept Russian, the text gives the labels |
| handwritten sketches with English labels (`led.jpg`, `led-states.jpg`, `semaphore-scheme.png`, `semaphore-walker.jpg`) | redrawn / relabelled in a handwritten style |
| other handwritten sketches (`simple-led.jpg`, `semaphore-hsm-drawing*`, `pump*-diagram.jpg`, `final-test-6.jpg`) | kept Russian, a *Labels:* line under each translates them |
| photos and figures without Russian text | copied |

## Updating

1. Translate the changed passages of the Russian chapter into `en/` keeping the names above.
2. Diagrams: translate the names in `diagrams/<N>/<name>.graphml` into
   `en/diagrams/<N>/<name>.graphml`, then export the SVG with the CyberiadaPro editor:
   `CyberiadaHSM-Editor/graphml2svg.sh en/diagrams/<N>/<name>.graphml`.
3. Figures with text: replace the labels so that they match the names used in the text.
