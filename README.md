# 2D OpenGL Project - Air Conditioner Simulation

This project is a 2D simulation of an air conditioner unit, implemented using OpenGL (version 3.0+), the programmable pipeline, shaders, and the FreeType library for text rendering. The application runs in full-screen mode and includes all required techniques from the assignment.

## Demo
- [Here](https://youtu.be/X1W_K9-OGoE) you can find a short demo of the working application.

## Technologies Used
- **OpenGL 3.3 Core** (programmable pipeline)
- **GLFW** - window and input handling  
- **GLEW** - OpenGL function loading  
- **FreeType** - text rendering  
- **C++**

## Features

### Air Conditioner Unit
- A white rectangle at the top of the screen represents the AC unit.
- The unit includes:
  - A lamp (turned on/off with mouse click)
  - Three screens (desired temperature, measured temperature, status icon)
  - A flap that opens/closes at a constant speed

### Controls
- **Left Mouse Click on the lamp** - turns the AC on/off  
- **Arrow Up/Down** - increases/decreases the desired temperature (range: -10°C to 40°C)  
- **SPACE** - empties the water basin  
- **ESC** - exits the application  

### Water Basin
- A transparent basin is placed below the AC.
- Water fills the basin gradually every second using a light blue rectangle whose height increases over time.
- If the basin becomes full → the AC automatically turns off.
- The AC cannot be turned back on until the basin is emptied (SPACE).

### AC Screens
- **Screen 1:** desired temperature (initial: 24°C)  
- **Screen 2:** measured temperature (initial: 30°C, gradually changes toward desired)  
- **Screen 3:**
  - 🔥 flame icon if desired temp > measured temp  
  - ❄️ snowflake if desired temp < measured temp  
  - ✅ check mark if they are equal  

### Cursor
- The cursor uses a texture resembling a remote controller, with its laser pointer in the top-left corner.

### Rendering & Other Requirements
- Full-screen display  
- Frame limiter at **75 FPS**  
- Semi-transparent texture in the corner containing the student's name, surname, and index  
- Implemented techniques: shaders, uniforms, transparency, textures, mouse & keyboard input

## Run Instructions
1. Install dependencies (GLFW, GLEW, FreeType).
2. Build the project.
3. Run the executable - the application launches in full-screen mode.
