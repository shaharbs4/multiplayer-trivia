# Trivia Project

A multiplayer trivia game built in C++ and C#.

### Versions video demos

https://drive.google.com/drive/u/0/folders/1wjf_WNApqSNEEok3EfqYY7P5xsdJ4BQE

# bonus

 - client add question to DB
 - Hashing passwords in DB
 



 # Crypto++ Installation Guide for Visual Studio (x64 Debug)

## Prerequisites
- Visual Studio installed
- A C++ project open in Visual Studio

---

## Step 1 — Install via NuGet

1. In Visual Studio, go to **Project → Manage NuGet Packages**
2. Click the **Browse** tab
3. Search for `cryptopp`
4. Select **`cryptopp`** by smasherprog (the one with ~178K downloads)
5. Click **Install** and accept any prompts
6. Wait for it to finish

---

## Step 2 — Add the library path to the linker

The NuGet package does **not** wire up the linker automatically. You need to do this manually.

### 2a — Find the .lib file on disk

1. Open File Explorer and navigate to your solution folder (where the `.sln` file is)
2. Open the `packages` folder
3. Open `cryptopp.v140.5.6.5.2`
4. Open `lib → native → v140 → windesktop → msvcstl → x64 → Debug → md`
5. You should see `cryptopp.lib` inside — **copy the folder path** from the address bar (not the file itself)

The full path will look like:
```
C:\...\YourSolution\Trivia\packages\cryptopp.v140.5.6.5.2\lib\native\v140\windesktop\msvcstl\x64\Debug\md
```

### 2b — Tell Visual Studio where to find the .lib file

1. Right-click your project in Solution Explorer → **Properties**
2. Make sure **Configuration** is set to `Active(Debug)` and **Platform** to `Active(x64)` at the top
3. Go to **Linker → General → Additional Library Directories**
4. Click the dropdown → **Edit**
5. Click the empty line at the top of the text area
6. Paste the folder path you copied (no quotes)
7. Click **OK**

### 2c — Tell the linker which .lib file to use

1. Still in Project Properties, go to **Linker → Input → Additional Dependencies**
2. Click the dropdown → **Edit**
3. Add `cryptopp.lib` on a new line at the top
4. Click **OK → OK**

---

## Step 3 — Verify it works

Add this to any `.cpp` file and build:

```cpp
#include <cryptopp/sha.h>
```

If it compiles with no errors, Crypto++ is fully installed and ready to use.

---

## Troubleshooting

| Error | Cause | Fix |
|---|---|---|
| `cannot open file 'cryptopp.lib'` | Library path not set | Redo Step 2b |
| `unresolved external symbol` (many errors) | `.lib` not added to linker input | Redo Step 2c |
| Include errors (`no such file`) | NuGet didn't install correctly | Redo Step 1 |
| Wrong architecture | Using Win32 path for x64 project | Make sure path contains `x64` not `Win32` |
