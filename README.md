# Tasks

Below is a list of tasks to help you get familiar with Box2D. You may complete these tasks in any order. The goal is to be able to perform similar tasks in the next session independently. 

You are **not** allowed to change branches in the repository.

You are **not** allowed to use any other aid, including the internet.


1. Create a box on a left mouse click
    1. Implement createBox. 
    2. The function definition should be `void createBox(b2World &world, int x, int y)`
    3. The box should spawn where the mouse was clicked
    4. The box should fall to the ground when it spawns
    5. The dimensions of a box is 32x32 in pixels
    6. Density should be 1 and friction 0.7
2. Simulate physics
    1. Use a timestep of 1/60 of a second.
    2. Use 8 iterations for velocity.
    3. Use 3 iterations for position.
3. Draw the boxes and ground
    1. Use `assets/ground.png` for the ground, and `assets/box.png` for the boxes

---

Run 

```bash
$ cmake -S . -B build
```

To compile and run the project:

```bash
$ cmake --build build && ./build/main
```