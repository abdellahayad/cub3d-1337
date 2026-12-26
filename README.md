# cub3D

A 3D maze explorer inspired by Wolfenstein 3D, written in C with the MiniLibX graphics library. It uses raycasting to turn a 2D map into a first-person view. Team project from the 42 curriculum at 1337.

![cub3D gameplay](docs/demo.gif)

*Bonus version, exploring maps/sub_map.cub*

## Features

- Textured walls, with a different texture for each direction
- Configurable floor and ceiling colours
- Wall collisions
- Validation of the map, textures and colours
- **Bonus:** mouse look and an animated on-screen sprite

## Build

Requires macOS with MiniLibX installed.

```sh
make          # builds cub3D
make bonus    # builds cub3D_bonus
```

## Usage

```sh
./cub3D maps/sub_map.cub
```

| Key | Action |
| --- | --- |
| `W` `A` `S` `D` | Move |
| Left / right arrows | Turn |
| Mouse (bonus) | Turn |
| `Esc` | Quit |

## Map format

A `.cub` file sets the four wall textures (`NO`, `SO`, `WE`, `EA`), the floor (`F`) and ceiling (`C`) colours in RGB, then the map: `1` is a wall, `0` is empty space, and `N`, `S`, `E` or `W` is the player's start position and direction.

## Authors

- [Abdellah Ayad](https://github.com/abdellahayad)
- [Mohamed Idbellaali](https://github.com/idbella-med)
