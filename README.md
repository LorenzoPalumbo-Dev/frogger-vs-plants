# Frogger vs Plants — concurrent terminal game in C

A remake of the arcade classic **Frogger** for the Linux terminal, with a twist: evil peashooter plants that shoot at the frog, a frog that shoots back, crocodiles to ride across a radioactive river and a time limit for every den.

Operating Systems course project, University of Cagliari (2024). The same game is built **twice**, to compare two concurrency models:

| Version | Concurrency model |
|---|---|
| [`versione_processi/`](versione_processi) | One **process** per game entity (`fork`), communicating with the main loop through a **pipe**; processes are stopped with signals (`kill`) |
| [`versione_thread/`](versione_thread) | One **thread** per game entity (`pthread_create`), sharing a buffer protected by **mutexes and semaphores** |

## Features

- ncurses graphics with custom ASCII sprites and colours
- Main menu, settings (custom key bindings, difficulty, volume), pause menu, in-game guide and credits
- Frog with lives, projectiles and a 75-second timer per den
- Enemy plants that shoot, die and drop seeds that grow into new plants
- River lanes with crocodiles at different speeds; some turn "angry" and sink
- Mine field, bonus lives, win and game-over screens

## Build and run

Requires Linux, `gcc` and `libncurses-dev`.

```bash
cd versione_thread        # or versione_processi
make
./project.out
```

The game opens full screen; play it in a large terminal window.

Sound effects are not included in this repository because they come from third-party games: see `sound_effect/README.md`. Without them the game runs silently.

## Authors

Alberto Giacalone and Lorenzo Palumbo.
