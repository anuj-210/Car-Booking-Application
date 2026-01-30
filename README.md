# Car Booking Application - Single File Version (FIXED)

This is a complete Qt-based car booking application in a single `.cpp` file with proper include statements.

## Files Included

1. **main.cpp** - Complete application source code
2. **CarBookingApp.pro** - Qt project file

## Quick Start

### Compilation Steps

```bash
# Step 1: Generate Makefile
qmake CarBookingApp.pro

# Step 2: Compile
make

# Step 3: Run
./CarBookingApp       # Linux/Mac
CarBookingApp.exe     # Windows
```

### Alternative: Use Qt Creator

1. Open Qt Creator
2. File → Open File or Project
3. Select `CarBookingApp.pro`
4. Click "Configure Project"
5. Press Ctrl+R to build and run

## Login Credentials

- **Username**: `admin`
- **Password**: `admin123`

## Features

### 1. Add Car
- Car Number (e.g., ABC123)
- Brand (e.g., Toyota, Honda, BMW)
- Car Type: Mini, Sedan, SUV, Premium
- Fare per km

### 2. Book Car
- Passenger Name
- Age
- Gender (Male/Female)
- Pickup Point
- Destination
- Select from available cars

## Data Storage

- **carData.txt** - Stores available cars
  Format: `CarNumber Brand Fare Type`

- **bookCarData.txt** - Stores bookings
  Format: `Name Age PickupPoint Destination Gender CarDetails`

## Key Changes from Previous Version

✅ Fixed include statements - Now uses `#include <QtWidgets>`
✅ Changed MOC include to `#include "main.moc"`
✅ Updated .pro file with proper Qt modules

## Troubleshooting

### Error: "Cannot find -lQt5Widgets"
**Solution**: Make sure Qt is installed and in your PATH
```bash
# Check Qt installation
qmake --version

# If not found, install Qt:
# Ubuntu/Debian: sudo apt-get install qt5-default qtbase5-dev
# Fedora: sudo dnf install qt5-qtbase-devel
# macOS: brew install qt@5
```

### Error: "moc file not found"
**Solution**: Always run `qmake` first
```bash
make clean
qmake CarBookingApp.pro
make
```

### Error: Compilation warnings about deprecated features
**Solution**: These are just warnings, the app will still work. To suppress:
- Add `DEFINES += QT_DEPRECATED_WARNINGS` to .pro file

## How It Works

1. **Login Screen**
   - Validates credentials
   - Opens Main Menu on success

2. **Main Menu**
   - Two options: Add Car or Book Car
   - Color-coded buttons for easy navigation

3. **Add Car Dialog**
   - Input car details
   - Saves to carData.txt
   - Input validation

4. **Book Car Dialog**
   - Select from available cars
   - Enter passenger details
   - Removes booked car from inventory
   - Saves booking to bookCarData.txt

## Code Structure

```
main.cpp contains:
├── Helper Functions
│   └── getAlltheCarDetails() - Reads car data
├── AddCarDialog class - Add new cars
├── BookCarDialog class - Book available cars
├── MainMenu class - Navigation menu
├── LoginWindow class - Authentication
└── main() - Application entry point
```

## System Requirements

- Qt 5.9 or higher (Qt 6.x also supported)
- C++11 compatible compiler
- Operating System: Windows, Linux, or macOS

## Build from Command Line (Manual)

If you don't have qmake:

```bash
# Generate MOC file
moc main.cpp -o moc_main.cpp

# Compile (adjust Qt paths for your system)
g++ -o CarBookingApp main.cpp \
    -I/usr/include/x86_64-linux-gnu/qt5 \
    -I/usr/include/x86_64-linux-gnu/qt5/QtCore \
    -I/usr/include/x86_64-linux-gnu/qt5/QtGui \
    -I/usr/include/x86_64-linux-gnu/qt5/QtWidgets \
    -lQt5Core -lQt5Gui -lQt5Widgets \
    -fPIC -std=c++11
```

## Common Qt Installation Paths

**Linux (Ubuntu/Debian)**:
- Include: `/usr/include/x86_64-linux-gnu/qt5/`
- Libs: `/usr/lib/x86_64-linux-gnu/`

**macOS (Homebrew)**:
- Include: `/usr/local/opt/qt@5/include/`
- Libs: `/usr/local/opt/qt@5/lib/`

**Windows**:
- Typically: `C:\Qt\5.15.2\mingw81_64\`

## Testing the Application

1. Run the application
2. Login with admin/admin123
3. Add a test car:
   - Car No: TEST001
   - Brand: Toyota
   - Type: Sedan
   - Fare: 50
4. Book the car:
   - Name: John Doe
   - Age: 30
   - Pickup: Airport
   - Destination: Hotel
5. Check created files:
   - `carData.txt` (should be empty after booking)
   - `bookCarData.txt` (should contain booking)

## Notes

- The application creates data files in the current working directory
- Make sure you have write permissions
- Car list updates automatically after booking
- All dialogs use dark theme (#2c3e50)

## Support

For Qt installation help:
- Official Qt Downloads: https://www.qt.io/download
- Qt Documentation: https://doc.qt.io/

## License

Educational project - Free to use and modify
