# MapGeneration Architecture

High-level structure for the OpenGL 4.5 continent-generation simulation.

> **Build config:** `inc/build_config.hpp` (`BuildType::{Debug, Release}`, `BUILD_TYPE`) replaces `global_variables.hpp/.cpp`. `Simulation` is the single composition root.

---

## 1. Overview (Ownership & References)

Members inside `Simulation` are declared in teardown-safe order: `params` → `mouse_state` → `camera` → `main_window` → `main_planet`. Because C++ destroys members in reverse order, `Planet` and its `Shader` handles are released while the OpenGL context is still alive, before `Window` tears down GLFW.

```mermaid
---
id: 59c26380-1800-4f3a-b22f-7599a5778734
title: Ownership and access diagram
config:
    hideEmptyMembersBox: true
---
classDiagram
    class Simulation
    class SimulationParams
    class MouseState
    class Camera~ProjectionType~
    class Window
    class Planet
    class Shader

    %% Ownerships
    Simulation *-- SimulationParams : params
    Simulation *-- MouseState : mouse_state
    Simulation *-- Camera : camera
    Simulation *-- Window : main_window
    Simulation *-- "0..1" Planet : main_planet (unique_ptr)
    Planet *-- "1..*" Shader : owns

    %% Updates
    Window --> MouseState : callbacks update
    Window --> SimulationParams : key callbacks

    %% Reads
    Window ..> Camera : resize callback
    Camera ..> SimulationParams : reads mode, dt, home flag
    Camera ..> MouseState : reads cursor & scroll
    Planet ..> Camera : reads view & projection
```

---

## 2. Lifecycle (Init, Frame Loop & Teardown)

- `init()` methods return `int` (`0` on success, non-zero on error).
- In `Debug` builds, `glfwSetErrorCallback` and OpenGL 4.5 `glDebugMessageCallback` report errors immediately, complemented by `Simulation::check_errors()` each frame.

```mermaid
---
title: Main simulation flow
id: 958cfc7a-d90b-4f54-9923-299a1931af97
---
sequenceDiagram
    participant Main as main()
    participant Sim as Simulation
    participant Win as Window
    participant Cam as Camera
    participant Pln as Planet & Shader

    Note over Main,Pln: Startup — Simulation::init()
    Main->>Sim: init()
    Sim->>Win: init() (glfwInit, create window, gladLoadGL, GL_DEPTH_TEST, debug callbacks)
    Sim->>Cam: init(window.handle())
    Sim->>Pln: create unique_ptr of Planet (compile shaders, upload VAO/VBO/EBO)

    Note over Main,Pln: Frame Loop — Simulation::run()
    loop while !main_window.should_close()
        Sim->>Sim: update() — compute params.delta_time
        Sim->>Cam: update()
        Sim->>Pln: update()
        Sim->>Sim: render()
        Sim->>Pln: render()
        Sim->>Sim: check_errors() (glGetError / glfwGetError)
        Sim->>Win: swap_buffers() & poll_events()
    end

    Note over Main,Pln: Teardown — ~Simulation() (reverse member order)
    Sim->>Pln: ~Planet() & ~Shader() (glDeleteVertexArrays / Buffers / Program)
    Sim->>Win: ~Window() (glfwDestroyWindow, glfwTerminate)
```

---

## 3. Input Flow

- **Discrete events** (scroll, resize, future ImGui / toggle keys) enter through GLFW callbacks in `Window`.
- **Continuous camera controls** are polled synchronously in `Camera::update()` via `glfwGetKey` / `glfwGetMouseButton` / `glfwGetCursorPos`.
- `ProjectionType` is a compile-time template parameter on `Camera` (default `PERSPECTIVE`); `MovementConstraint` switches at runtime via `SimulationParams::curr_camera_type` (default `PINPOINTED`).

```mermaid
---
title: Input handling
id: fee8cd60-aff1-45bc-b8fd-c98e3febd3ad
---
flowchart LR
    subgraph GLFW["GLFW Events & Polling"]
        direction TB
        ScrollEv["Scroll event"]
        ResizeEv["Framebuffer resize"]
        KeyEv["Discrete key event (ImGui later)"]
        SyncPoll["Sync poll: glfwGetKey / RMB / CursorPos"]
    end

    subgraph Win["Window (Callbacks)"]
        direction TB
        ScrollCB["scroll_callback"]
        ResizeCB["on_framebuffer_resize"]
        KeyCB["key_callback"]
    end

    subgraph State["Shared State"]
        direction TB
        MS["MouseState (xpos, ypos, last_xpos, last_ypos, scroll_yoffset)"]
        SP["SimulationParams (curr_camera_type, is_paused, simulation_speed, return_to_home, delta_time)"]
    end

    subgraph Cam["Camera (compile-time ProjectionType)"]
        direction TB
        CamUpdate["Camera::update()"]
        Home["return_to_home or FREE_ROAM to PINPOINTED: reset_to_home()"]
        Pin["PINPOINTED (default): RMB orbits (0,0,0), scroll changes orbit radius (no WASD)"]
        Free["FREE_ROAM: WASD + Space/Shift, RMB look, scroll zooms FOV/ortho"]
        Proj["on_resize() updates projection matrix"]
    end

    ScrollEv --> ScrollCB --> MS
    KeyEv --> KeyCB --> SP
    ResizeEv --> ResizeCB --> Proj

    MS --> CamUpdate
    SP --> CamUpdate
    SyncPoll --> CamUpdate

    CamUpdate --> Home
    CamUpdate --> Pin
    CamUpdate --> Free
```

---

## 4. Render Flow

```mermaid
---
title: Instruction flow
---
flowchart TD
    Start["Simulation::render()"]
    Clear["glClearColor() & glClear(COLOR_BUFFER_BIT | DEPTH_BUFFER_BIT)"]
    PlanetRender["Planet::render()"]
    UseShader["planet_shader.use()"]
    FetchMats["Read view & projection matrices from Camera&"]
    UploadMats["planet_shader.set_mat4('view', ...) & set_mat4('projection', ...)"]
    BindVAO["glBindVertexArray(VAO)"]
    Draw["glDrawElements(GL_TRIANGLES, index_count, GL_UNSIGNED_INT, nullptr)"]
    CheckErr["Simulation::check_errors()"]
    Swap["Window::swap_buffers() & poll_events()"]

    Start --> Clear --> PlanetRender --> UseShader --> FetchMats --> UploadMats --> BindVAO --> Draw --> CheckErr --> Swap
```
