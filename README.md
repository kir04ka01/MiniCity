# Mini City

A tiny GTA-style prototype in four languages with the same rules: drive the car `@` around the city,
grab all 5 `$`, and every pickup calls one more cop `C`. A cop catching you ends the game.

- `cpp/`: `g++ -std=c++17 -O2 main.cpp -o city && ./city`
- `csharp/`: `dotnet run` (.NET 8+)
- `rust/`: `cargo run`
- `js/`: open `index.html` in a browser (on-screen arrows work on phones)

Controls in the console versions: w/a/s/d + Enter, q to quit. No external libraries.
