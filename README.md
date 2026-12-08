# Tasks

You may complete these tasks in any order. 

If a task is too difficult, skip to the next one. 

Partially correct solutions are considered.

You are not allowed to interact with git in any way.

You are not allowed to use any aid at all. 

You have 30 minutes to work on this. If you can't progress further, either because task is too difficult, or if you have completed all the tasks, you may end this section early. 

1. Create a box on a left mouse click.
   1. Implement the function `createBox`.
      - Function definition: `void createBox(b2World &world, int x, int y)`
   2. The box should spawn where the mouse was clicked.
   3. The box should fall to the ground when it spawns.
   4. The box dimensions should be 64x64 pixels.
   5. Density should be 1 and friction should be 0.7.

2. Create a circle on a right mouse click.
   1. The circle should spawn where the mouse was clicked.
   2. Implement the function `createCircle`.
      - Function definition: `void createCircle(b2World &world, int x, int y)`
   3. The circle dimensions should be 64x64 pixels.
   4. Density should be 1 and friction should be 0.7.

3. Draw the ground, the boxes, and the circles.
   1. Use `assets/ground.png` for the ground.
   2. Use `assets/box.png` for the boxes.
   3. Use `assets/circle.png` for the circles.

4. Simulate physics.
   1. Use a timestep of 1/60 of a second.
   2. Use 8 iterations for velocity.
   3. Use 3 iterations for position.

---

To build and run the project: 

```bash
cmake --build build & ./build/main
```