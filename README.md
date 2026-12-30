# 🎨 Pattern Studio

A **C++ desktop app** built with SFML 3 that brings 31 patterns into one window, with animated colourful output and source code in **C++ and Python**.

## 📌 Features
* 31 patterns in 4 categories
* Four pages: Home, Gallery, Studio and About
* Adjustable settings such as size, rows and symbols for most patterns
* Custom values for the spiral matrix
* Colour themes: Candy, Ocean, Sunset and Forest
* Light and dark mode
* Animated output, page transitions and a Replay button
* C++ and Python source viewer with syntax highlighting
* Copy the output or code, or save the output to `pattern.txt`
* Surprise Me button for a random pattern
* Full screen and window modes

## 🧩 Patterns

| Category | Patterns |
|:--|:--|
| Stars and shapes | Asterisk triangles, Diamond, Hollow diamond, Filled cross, Hollow cross, Half inverted star, Inverted triangle, Adjustable diamond, Butterfly, Heart, Zigzag wave |
| Numbers | Fibonacci diamond, Spiral matrix, Look and say, Pascal triangle, Floyd triangle, Number spiral, Number rings |
| Letters and boards | Alphabet triangle, Chess board |
| Fractals and art | Hexagon art, Sierpinski, Sierpinski carpet, Rule 30 automaton, Ulam prime spiral, Mandelbrot set, DNA helix, Slash maze, Ripple circles, Pinwheel, Fish |

## 🛠️ Technologies Used
* **Language:** C++17
* **Graphics:** SFML 3
* **Platform:** Windows (uses the Segoe UI and Consolas system fonts)

## 🚀 Getting Started

### 1️⃣ Install the Tools
In an MSYS2 UCRT64 terminal:
```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sfml
```

### 2️⃣ Clone the Repository
```bash
git clone https://github.com/syedairhakazmi/Pattern-Generator.git
cd Pattern-Generator
```

### 3️⃣ Compile
```bash
g++ -std=c++17 pattern_studio.cpp -o pattern_studio -lsfml-graphics -lsfml-window -lsfml-system
```

### 4️⃣ Run
```bash
./pattern_studio.exe
```

## 📁 Project Structure

| File | Purpose |
|:--|:--|
| `pattern_studio.cpp` | Interface, animations and app logic |
| `patterns.h` | The first 22 pattern programs |
| `extra.h` | 9 more patterns with their C++ and Python source |
| `sources.h` | C++ and Python source for the first 22 patterns |

## 📂 Example Output

Filled cross, size 5:
```
*               *
* *           * *
* * *       * * *
* * * *   * * * *
* * * * * * * * *
* * * *   * * * *
* * *       * * *
* *           * *
*               *
```

## 👩‍💻 Author
**Irha Azhar Kazmi**

## 📜 License
This project is open source and available under the [MIT License](LICENSE).
