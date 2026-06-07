# C Weather App — Learning Roadmap

> **Your stack:** Windows + MinGW · OpenWeatherMap API · ANSI-styled terminal UI  
> **Core C focus:** Pointers · Structs · Arrays · Memory management · String manipulation · File I/O · Makefiles

---

## How to use this guide

Each milestone has a **Goal**, a list of **tasks**, and a set of **key questions** to make you think before you write code.  
The questions are your design hints — answer them on paper first, then code. Your coach (me) is here whenever you get stuck.

---

## Environment Setup (Do this first)

Before any code, get your tools ready.

**Tasks:**
- [ ] Install [MinGW-w64](https://www.mingw-w64.org/) and confirm `gcc --version` works in PowerShell
- [ ] Install [curl for Windows](https://curl.se/windows/) — you'll use `libcurl` for HTTP requests
- [ ] Create a free account at [openweathermap.org](https://openweathermap.org/) and get your API key
- [ ] Install VS Code with the **C/C++** extension (IntelliSense, debugging)
- [ ] Create your project folder: `C_Weather_App/` with the subfolders below

**Recommended folder structure:**
```
C_Weather_App/
├── src/          ← all your .c source files
├── include/      ← all your .h header files
├── lib/          ← third-party libraries (cJSON, libcurl)
├── config/       ← config.txt will live here
├── Makefile
└── README.md
```

---

## Milestone 1 — Project Setup & Makefile

**Goal:** Compile a multi-file C project without typing `gcc` manually every time.

### What you need to learn
A `Makefile` is a recipe file. You define *targets* (things to build) and *dependencies* (what each target needs). `make` figures out what to recompile.

### Tasks
- [ ] Create `src/main.c` with a bare-bones `main()` that prints `"Weather App starting..."`
- [ ] Write a `Makefile` that:
  - Has a variable `CC = gcc` and `CFLAGS = -Wall -Wextra`
  - Has an `all` target that compiles all `.c` files in `src/` into a single executable `weather.exe`
  - Has a `clean` target that deletes the executable
- [ ] Run `make` and `make clean` successfully

### Key questions to answer before coding
1. What is the difference between a *target*, a *dependency*, and a *recipe* in a Makefile?
2. Why is `-Wall -Wextra` a good habit even when your code compiles without it?
3. How do you tell `make` to look for `.c` files in the `src/` folder?

---

## Milestone 2 — Core Data Structures

**Goal:** Model the weather data as a C struct and practice using pointers to structs.

### What you need to learn
A `struct` lets you group related data. A pointer to a struct lets you pass that data around efficiently without copying it. The `->` operator accesses a struct member through a pointer.

### Tasks
- [ ] Create `include/weather.h` and define a `WeatherData` struct containing:
  - `char city_name[64]`
  - `float temperature`
  - `float feels_like`
  - `float uv_index`
  - `float precipitation`
  - `float humidity`
  - `int air_quality_index`  *(AQI is 1–5 scale in OpenWeatherMap)*
- [ ] Create `src/weather.c` and write a function `void print_weather(const WeatherData *data)` that prints each field to the terminal
- [ ] In `main.c`, declare a `WeatherData` variable, fill its fields manually (hardcoded), and call `print_weather()` passing its address

### Key questions to answer before coding
1. Why pass `const WeatherData *data` instead of passing the struct by value?
2. What is the difference between `data.temperature` and `data->temperature`? When do you use each?
3. Why is `char city_name[64]` a fixed-size array instead of `char *city_name`? What trade-off does that create?

### Milestone checkpoint
You should be able to run your app and see hardcoded weather data printed to the terminal.

---

## Milestone 3 — Styled Terminal UI

**Goal:** Make the output look like a proper weather card using ANSI escape codes.

### What you need to learn
ANSI escape codes are special character sequences that tell the terminal to change colour, move the cursor, etc. They look like `\033[31m` (red text) or `\033[0m` (reset). Windows 10+ supports these natively in the new Windows Terminal.

### Tasks
- [ ] Create `include/ui.h` and `src/ui.c`
- [ ] Define an array of ANSI colour code strings (e.g., `COLOR_BLUE`, `COLOR_RESET`, etc.)
- [ ] Write a function `void render_weather_card(const WeatherData *data)` that prints a formatted card like:

```
╔══════════════════════════════╗
║   London                     ║
╠══════════════════════════════╣
║  Temp       : 22°C           ║
║  Feels like : 19°C           ║
║  Humidity   : 65%            ║
║  UV Index   : 5              ║
║  Precip.    : 0.2 mm         ║
║  Air Quality: Good           ║
╚══════════════════════════════╝
```

- [ ] Colour-code values: blue for cold temps, red for high UV, etc.
- [ ] Convert the numeric AQI (1–5) into a human-readable string (`"Good"`, `"Fair"`, `"Moderate"`, `"Poor"`, `"Very Poor"`) — write a helper function for this

### Key questions to answer before coding
1. Where should the AQI-to-string conversion logic live — in `ui.c` or `weather.c`? Why?
2. How do you format a `float` to show exactly one decimal place using `printf`?
3. What does `\033[0m` do, and why is it important to call it at the end of every coloured line?

---

## Milestone 4 — File I/O & Config

**Goal:** Read the API key from a config file so it is never hardcoded in your source code.

### What you need to learn
`fopen`, `fgets`, `sscanf`, and `fclose` are the core File I/O functions in C. Parsing a `key=value` format file is a great string manipulation exercise.

### Tasks
- [ ] Create `config/config.txt` with the line: `api_key=YOUR_KEY_HERE`
- [ ] Create `include/config.h` with a `Config` struct that holds `char api_key[64]`
- [ ] Write a function `int load_config(const char *filepath, Config *out)` in `src/config.c` that:
  - Opens the file
  - Reads each line with `fgets`
  - Uses `sscanf` (or `strstr`/`strchr`) to parse `key=value` pairs
  - Stores the API key in `out->api_key`
  - Returns `0` on success, `-1` on failure
- [ ] Call `load_config()` in `main()` and print the key to confirm it loaded (then delete that print before the next milestone)

### Key questions to answer before coding
1. What does `fopen` return if the file does not exist? How should you handle that?
2. `fgets` includes the newline `\n` at the end of each line. How will you strip it before parsing?
3. Why is it important to `fclose` the file even if parsing fails partway through?

### Milestone checkpoint
Running the app should load the config file and your main function should have access to the API key.

---

## Milestone 5 — HTTP Requests with libcurl

**Goal:** Make a real HTTP GET request to OpenWeatherMap and store the raw JSON response.

### What you need to learn
`libcurl` is the standard C library for making HTTP requests. It uses a *callback function* — a function pointer you pass to curl — which curl calls every time it receives a chunk of data.

This is your first encounter with **function pointers** and **dynamic memory**.

### Tasks
- [ ] Link libcurl in your Makefile (`-lcurl`)
- [ ] Create `src/api.c` and `include/api.h`
- [ ] Define a `ResponseBuffer` struct with `char *data` and `size_t size`
- [ ] Write a static callback function `write_callback(void *contents, size_t size, size_t nmemb, void *userp)` — this is the function curl calls with each data chunk
  - Inside it, use `realloc` to grow `userp->data` and append the new chunk
- [ ] Write `int fetch_weather(const char *city, const char *api_key, ResponseBuffer *out)` that:
  - Builds the API URL string (use `snprintf`)
  - Initialises curl, sets the URL and callback
  - Performs the request
  - Returns `0` on success, `-1` on error
- [ ] In `main()`, call `fetch_weather` and `printf` the raw JSON string to the terminal

### The OpenWeatherMap endpoints you will need
- Current weather: `https://api.openweathermap.org/data/2.5/weather?q={city}&appid={key}&units=metric`
- Air quality: `https://api.openweathermap.org/data/2.5/air_pollution?lat={lat}&lon={lon}&appid={key}`

### Key questions to answer before coding
1. Why does `write_callback` receive data in *chunks* rather than all at once?
2. What is `realloc`? How is it different from `malloc`? What must you check after calling it?
3. Who is responsible for freeing `ResponseBuffer.data`? Where in the code should that happen?
4. What is a function pointer, and why does curl require you to use one here?

---

## Milestone 6 — JSON Parsing with cJSON

**Goal:** Parse the raw JSON from the API and populate your `WeatherData` struct.

### What you need to learn
JSON parsing in C is manual — there is no magic. You will use [cJSON](https://github.com/DaveGamble/cJSON), a lightweight single-file C library. It represents JSON as a tree of `cJSON` nodes that you navigate with helper functions.

### Tasks
- [ ] Download `cJSON.c` and `cJSON.h` and place them in `lib/`
- [ ] Add `lib/cJSON.c` to your Makefile compilation
- [ ] Write `int parse_weather(const char *json, WeatherData *out)` in `src/api.c` that:
  - Calls `cJSON_Parse(json)` to get the root node
  - Navigates to nested fields: `main.temp`, `main.feels_like`, `main.humidity`, `weather[0].description`
  - Uses `cJSON_GetObjectItemCaseSensitive` to walk the tree
  - Copies values into the `WeatherData` struct
  - Calls `cJSON_Delete` on the root when done (memory management!)
- [ ] Do the same for the air quality JSON response

### Key questions to answer before coding
1. What does `cJSON_Parse` return if the JSON is malformed? How do you check for this?
2. `cJSON_GetObjectItemCaseSensitive` returns a pointer. What must you check before using it?
3. How do you copy a C string safely from a `cJSON` node into a fixed-size `char[]` field?

### Milestone checkpoint
Run the app, enter a city, and see real live data printed in your styled weather card.

---

## Milestone 7 — Search Function & User Input

**Goal:** Let the user type a city name and get live results. Connect all the pieces.

### Tasks
- [ ] Write a search loop in `main()`:
  1. Prompt the user: `"Enter city name (or 'quit' to exit): "`
  2. Read input with `fgets` (not `scanf` — why?)
  3. Strip the trailing newline from the input
  4. Call `fetch_weather`, then `parse_weather`, then `render_weather_card`
  5. Free `ResponseBuffer.data` after each request
  6. Repeat until the user types `"quit"`
- [ ] Handle edge cases: empty input, city not found (API returns a `"cod": 404` response)

### Key questions to answer before coding
1. Why is `fgets` safer than `scanf` for reading user input strings?
2. City names can contain spaces (e.g., `"New York"`). Does that cause problems with your URL builder? How do you deal with spaces in a URL? *(Hint: look up URL encoding — spaces become `%20`)*
3. What happens if the user presses Enter without typing anything? How will you detect and handle that?

---

## Milestone 8 — Memory Management Audit

**Goal:** Make sure your app has zero memory leaks.

### Tasks
- [ ] Go through every `malloc` and `realloc` call and confirm there is a matching `free`
- [ ] Check every early-return error path — if you allocate memory and then hit an error, do you free before returning?
- [ ] Download and run [Dr. Memory](https://drmemory.org/) on Windows (the valgrind equivalent) and fix any reported leaks
- [ ] Add `NULL` checks after every `malloc`/`realloc` call

### Key questions to answer before coding
1. If `realloc` fails, it returns `NULL` — but the original pointer is still valid. What is the danger of writing `ptr = realloc(ptr, new_size)` directly?
2. What tool or technique can you use to find a memory leak when you cannot use `valgrind`?

---

## Milestone 9 — Polish & Stretch Goals

**Goal:** Make the app feel complete and explore extra C concepts.

Pick any that interest you:

- [ ] **Loading indicator** — print `"Fetching weather..."` while the request is in flight
- [ ] **Result caching** — save the last result to `config/cache.txt` (File I/O practice), and load it on startup so the app shows the last city instantly
- [ ] **Multiple cities** — use a `WeatherData` array to hold results for up to 5 cities and display them side by side
- [ ] **Unit toggle** — let the user press `C` or `F` to switch between Celsius and Fahrenheit (pointer-based update)
- [ ] **Colour by value** — dynamically choose colours based on temperature range, UV level, AQI score

---

## Key Milestones Summary

| # | Milestone | What you practise |
|---|-----------|-------------------|
| 0 | Environment setup | Toolchain, project hygiene |
| 1 | Makefile | Build system, multi-file projects |
| 2 | WeatherData struct | Structs, pointers, header files |
| 3 | Terminal UI | Arrays, string formatting, ANSI codes |
| 4 | Config file | File I/O, string parsing |
| 5 | HTTP with libcurl | Function pointers, dynamic memory, realloc |
| 6 | JSON parsing | Pointer traversal, cJSON, memory cleanup |
| 7 | Search loop | User input, string manipulation, error handling |
| 8 | Memory audit | malloc/free discipline, Dr. Memory |
| 9 | Polish | Your choice |

---

## Rules of Engagement

1. **Write code before asking for it.** Try the task, get stuck, then ask. You will learn more from a 30-minute struggle than from reading a solution.
2. **Compile often.** Don't write 100 lines and then compile. Add one function, compile, test.
3. **Read the compiler warnings.** `-Wall -Wextra` will catch many bugs before they bite you at runtime.
4. **Ask about the *why*, not just the *how*.** "Why does this crash?" is a better question than "What is the code?"

Good luck — start with Milestone 1. Come back here when you are done with each step.
