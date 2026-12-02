# Sand Falling Simulation

This hand-by-hand tutorial is wrote by myself to teach myself how to write a sand-falling mini game.

What is Sand Falling?
>Is an application example of **[[cellular automaton]]**

Further question: What is **cellular automaton**?

Definition: 
is a discrete computational model made of a grid of cells, each holding one of a finite number of states, that updates simultaneously in steps using a fixed rules based on neighboring cells

How it works?
- Grid (Lattice): Cells are arranged in a line (1D), a grid (2D), or higher dimensions.
- State: Each cell has a finite state - often binary (such as `0` or `1`, or alive vs. dead).
- Neighborhood & Rule: At each discrete time step, every cell applies the same rule simultaneously based on its own state and nearby cells.

---

## Step 1: Crate a prototype



A falling-sand cellular automaton in C++. 
Currently a console prototype; an SFML version is planned.

![Console prototype|378](docs/console-sand.gif)


> [!NOTE]
> 蓝色提示框

> [!TIP]
> 绿色提示框

> [!WARNING]
> 黄色提示框

