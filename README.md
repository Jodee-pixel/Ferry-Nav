# Ferry-Nav
A C++ Inter-Island Ferry Booking System designed to manage ferry reservations between Grenada, Carriacou and Petite Martinique. It features a user-friendly interface, seat availability tracking, booking cancellations, reservation searches and automatic waitlist management using arrays, queues, linked lists, linear search and insertion sort.


# Ferry Nav

Ferry Nav is a console-based Grenada ferry reservation system.

## Run the Executable

1. Open **Ferry Nav** in File Explorer.
2. Double-click `ferrynav.exe`, or run it from PowerShell:

   ```powershell
   cd "C:\Users\Janae\OneDrive\Desktop\Ferry Nav"
   .\ferrynav.exe
   ```

## Build from Source

### Windows with MSYS2

1. Install MSYS2.
2. Open the **MSYS2 UCRT64** terminal.
3. Install the C++ compiler:

   ```bash
   pacman -S --noconfirm mingw-w64-ucrt-x86_64-gcc
   ```

4. Compile and run the program:

   ```bash
   cd "/c/Users/Janae/OneDrive/Desktop/Ferry Nav"
   g++ ferrynav.c++ -std=c++17 -Wall -Wextra -pedantic -o ferrynav.exe
   ./ferrynav.exe
   ```

If `g++` is not recognized in Windows PowerShell, add the MSYS2
compiler directory to the current session first:

```powershell
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
cd "C:\Users\Janae\OneDrive\Desktop\Ferry Nav"
g++ ferrynav.c++ -std=c++17 -Wall -Wextra -pedantic -o ferrynav.exe
.\ferrynav.exe
```

### Windows with Visual Studio

1. Install **Visual Studio** with the **Desktop development with C++** workload.
2. Open `ferrynav.c++` in Visual Studio.
3. Select **Build > Build Solution** or press `Ctrl+Shift+B`.
4. Run it with **Debug > Start Without Debugging** or press `Ctrl+F5`.

## Using the Program

Choose one of the numbered menu options:

- `1`: View ferry trips
- `2`: Book a ferry seat
- `3`: Cancel a reservation
- `4`: Search for a reservation
- `5`: View all confirmed bookings
- `6`: View passenger waiting lists
- `7`: Sort trips by departure time
- `8`: Exit
