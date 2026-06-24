# 🎮 2D Platformer Game

A classic 2D side-scrolling platformer game built with Godot 4, featuring smooth physics, animated sprites, and reusable cinematic tools.

![Platformer Screenshot](platformer_screenshot.png)

## ✨ Features

### Core Gameplay
-   **Smooth Player Controller**: Custom CharacterBody2D implementation with:
    -   Variable jump height (tap vs hold)
    -   Coyote time for forgiving jumps
    -   Jump buffering for responsive controls
    -   Ground detection with slope handling
    -   Wall slide and jump mechanics

### Visuals & Animation
-   **Animated Character**: Sprite2D with custom animation system:
    -   IDLE (loop)
    -   RUN (transition from idle)
    -   JUMP (start -> apex -> fall)
    -   FALL
    -   SLIDE (wall interaction)
-   **Pixel Art Style**: 16-bit inspired graphics with tilemap backgrounds
-   **Parallax Scrolling**: Creates depth in the background layers

### Cinematic Tools
-   **Reusable Camera System**: Camera2D with built-in:
    -   Drag and ease-in/ease-out for smooth movement
    -   Bounds limiting to world boundaries
    -   Transition manager for cutscenes
-   **Cinematic Director Node**: Pre-configured scene tree for:
    -   Camera focus tracking
    -   Character guidance
    -   UI management
    -   Event handling
    -   Easy reuse across different game levels

### Level Design
-   **Tilemap Levels**: Built with Godot's TileMap node:
    -   Platform layers with proper collision
    -   Background layers for visual depth
    -   Modular design for easy level expansion

### Architecture
-   **Signal-Based Communication**: Decoupled architecture using Godot signals:
    -   `camera_changed`: Notify when camera focus updates
    -   `animation_finished`: Track animation completion
    -   `state_changed`: Monitor character state transitions
-   **Object-Oriented Design**: Clear separation of concerns between:
    -   Player controller
    -   Camera manager
    -   Cinematic system
    -   Animation controller

## 📂 Project Structure

```
promise
├── CNAME
├── data.csv
├── docs/
│   ├── cinematic_system.md
│   └── animation_system.md
├── platformer_1/
│   ├── main_menu.tscn
│   ├── game.tscn
│   ├── player.tscn
│   ├── camera_manager.tscn
│   ├── cinematic_director.tscn
│   ├── assets/
│   │   ├── player/
│   │   │   ├── hero_run.png
│   │   │   ├── hero_jump.png
│   │   │   └── hero_idle.png
│   │   └── tileset/
│   │       ├── tileset_01.tres
│   │       └── background_01.png
│   └── scripts/
│       ├── main_menu.gd
│       ├── game.gd
│       ├── player.gd
│       ├── camera_manager.gd
│       ├── cinematic_director.gd
│       ├── animations/player_animator.gd
│       └── cinematics/camera_controller.gd
└── platformer_2/
    ├── game.tscn
    ├── player.tscn
    └── ... (same structure)
```

## 🛠️ Technical Details

### Player Controller (`player.gd`)

```gdscript
# Core physics controller with custom mechanics
extends CharacterBody2D

# Physics properties
const SPEED = 100.0
const JUMP_VELOCITY = -350.0
const GRAVITY = 900.0
const WALL_SLIDE_SPEED = 60.0

# State variables
var velocity = Vector2.ZERO
var is_sliding = false
var is_jumping = false

# Input actions
const ACTION_LEFT = "move_left"
const ACTION_RIGHT = "move_right"
const ACTION_JUMP = "jump"

func _physics_process(delta: float) -> void:
    # Apply gravity
    if not is_on_floor():
        velocity.y += GRAVITY * delta
    
    # Handle wall slide
    if is_on_wall():
        is_sliding = true
        velocity.y = WALL_SLIDE_SPEED
        
    # Handle horizontal movement
    var direction = Input.get_axis(ACTION_LEFT, ACTION_RIGHT)
    if direction != 0:
        velocity.x = direction * SPEED
        $Sprite2D.flip_h = direction < 0
    else:
        velocity.x = move_toward(velocity.x, 0, SPEED * 0.1)
    
    # Handle jump
    if Input.is_action_just_pressed(ACTION_JUMP) and is_on_floor():
        velocity.y = JUMP_VELOCITY
        is_jumping = true
    
    move_and_slide()
    
    # Update animation state
    update_animation()
```

### Animation System (`player_animator.gd`)

```gdscript
# Custom animation controller with sprite management
extends Node

# Animation states
enum {IDLE, RUN, JUMP, FALL, SLIDE}

# State machine
var current_state = IDLE
var current_animation = ""
var direction = 1  # 1 for right, -1 for left

# State transitions
const transitions = {
    IDLE: {run: RUN, jump: JUMP},
    RUN:  {idle: IDLE, jump: JUMP},
    JUMP: {fall: FALL},
    FALL: {idle: IDLE, slide: SLIDE},
    SLIDE: {idle: IDLE}
}

# Animation mapping
const animations = {
    IDLE: "idle",
    RUN:  "run",
    JUMP: "jump",
    FALL: "fall",
    SLIDE: "slide"
}

# Animation durations
const durations = {
    IDLE: 1.0,
    RUN:  0.15,
    JUMP: 0.2,
    FALL: 0.2,
    SLIDE: 0.3
}

func _init() -> void:
    # Connect animation signals
    $Sprite2D.animation_finished.connect(_on_animation_finished)

func _on_animation_finished() -> void:
    # Transition to next animation when current one finishes
    var next_anim = get_next_animation()
    if next_anim:
        play_animation(next_anim)

func get_next_animation() -> String:
    """Determine next animation based on current state and input"""
    if current_state == IDLE and Input.is_action_pressed(ACTION_RUN):
        return animations[RUN]
    elif current_state == RUN and not Input.is_action_pressed(ACTION_RUN):
        return animations[IDLE]
    elif current_state == IDLE and Input.is_action_just_pressed(ACTION_JUMP):
        return animations[JUMP]
    elif current_state == JUMP and not Input.is_action_pressed(ACTION_JUMP):
        return animations[FALL]
    elif current_state == FALL and Input.is_on_floor():
        return animations[IDLE]
    elif current_state == FALL and Input.is_on_wall():
        return animations[SLIDE]
    elif current_state == SLIDE and Input.is_on_floor():
        return animations[IDLE]
    
    return ""

func play_animation(anim_name: String) -> void:
    """Play specific animation with smooth transitions"""
    if $Sprite2D.animation != anim_name:
        $Sprite2D.play(anim_name)
        current_animation = anim_name
```

### Camera Controller (`camera_controller.gd`)

```gdscript
# Smart camera with smooth movement and focus tracking
extends Camera2D

# Configuration
const SMOOTH_TIME = 0.5
const MIN
