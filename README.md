# VaultShell - The Extensible Terminal

**VaultShell** is a powerful, extensible terminal written in C++ with a unique `.vsh` plugin system. It combines the familiarity of traditional shells with modern extensibility and Windows-native integration.

## Features

### 🚀 Core Features
- **Native Windows Integration** - Built specifically for Windows with full API support
- **Extensible Plugin System** - Load custom commands via `.vsh` DLL plugins
- **Rich Built-in Commands** - Essential commands like `cd`, `ls`, `echo`, `set`, `alias`, etc.
- **Variable Expansion** - Support for `$VAR` and `${VAR}` syntax
- **Command History** - Built-in history tracking and recall
- **Colorized Output** - Color-coded messages and file listings
- **Configuration Management** - Persistent settings and aliases

### 🧩 Plugin System (.vsh)
VaultShell's unique `.vsh` extension system allows you to:
- Create custom commands as C++ DLLs
- Hot-load and reload plugins without restarting
- Distribute and install plugins easily
- Access the full Windows API from plugins

### 📁 Directory Structure
```
VaultShell/
├── include/           # Header files
│   └── VaultShell.h   # Main header with all classes
├── src/               # Source files
│   ├── main.cpp       # Main entry point
│   ├── VaultShell.cpp # Core shell implementation
│   └── Utils.cpp      # Utilities and parser
├── plugins/           # Plugin source files
│   └── sysinfo_plugin.cpp # Example system info plugin
├── CMakeLists.txt     # Build configuration
└── README.md          # This file
```

## Building VaultShell

### Prerequisites
- **Windows 10/11**
- **CMake 3.16+**
- **Visual Studio 2019+** or **MinGW-w64**
- **Windows SDK**

### Quick Build
```bash
# Clone or navigate to VaultShell directory
cd VaultShell

# Create build directory
mkdir build
cd build

# Configure with CMake
cmake ..

# Build the project
cmake --build . --config Release

# The executable will be in build/bin/vaultshell.exe
```

### Advanced Build Options
```bash
# For Debug build
cmake --build . --config Debug

# To create installation package
cmake --build . --target package

# To install system-wide (run as Administrator)
cmake --install . --prefix "C:/Program Files/VaultShell"
```

## Usage

### Starting VaultShell
```bash
# Interactive mode
./vaultshell.exe

# Execute single command
./vaultshell.exe echo "Hello World"
```

### Built-in Commands

| Command | Description | Example |
|---------|-------------|---------|
| `cd [path]` | Change directory | `cd C:\\Users` |
| `ls [path]` | List directory contents | `ls` or `ls C:\\` |
| `pwd` | Print working directory | `pwd` |
| `echo [text]` | Print text | `echo Hello World` |
| `set VAR VALUE` | Set variable | `set name John` |
| `get VAR` | Get variable value | `get name` |
| `alias NAME CMD` | Create alias | `alias ll "ls -l"` |
| `history` | Show command history | `history` |
| `clear` or `cls` | Clear screen | `clear` |
| `help` | Show available commands | `help` |
| `version` | Show VaultShell version | `version` |
| `plugins` | List loaded plugins | `plugins` |
| `reload` | Reload all plugins | `reload` |
| `install plugin.dll` | Install plugin | `install sysinfo.dll` |
| `which CMD` | Find command location | `which notepad` |
| `time` | Show current time | `time` |
| `date` | Show current date | `date` |
| `exit [code]` | Exit shell | `exit` or `exit 0` |

### Variables and Expansion
```bash
# Set variables
set USERNAME JohnDoe
set WORKDIR C:\\Projects

# Use variables (both syntaxes work)
echo $USERNAME
echo ${WORKDIR}\\MyProject

# Environment variables also work
echo $PATH
echo $USERPROFILE
```

### Aliases
```bash
# Create aliases
alias ll "ls"
alias projects "cd C:\\Projects"
alias edit "notepad"

# Use aliases
ll
projects
edit myfile.txt

# Remove aliases
unalias ll
```

## Plugin Development

### Creating a .vsh Plugin

1. **Create Plugin Source** (e.g., `myplugin.cpp`):
```cpp
#include <windows.h>
#include <iostream>

extern "C" {
    // Required: Plugin initialization
    __declspec(dllexport) int plugin_init() {
        std::cout << "My Plugin loaded!" << std::endl;
        return 0;
    }
    
    // Required: Return comma-separated command list
    __declspec(dllexport) const char* plugin_get_commands() {
        return "hello,world";
    }
    
    // Command implementation
    __declspec(dllexport) int hello(int argc, char* argv[]) {
        std::cout << "Hello from plugin!" << std::endl;
        return 0;
    }
    
    __declspec(dllexport) int world(int argc, char* argv[]) {
        std::cout << "World says hi!" << std::endl;
        return 0;
    }
}

// Required: DLL entry point
BOOL APIENTRY DllMain(HMODULE, DWORD, LPVOID) {
    return TRUE;
}
```

2. **Compile Plugin**:
```bash
# Using Visual Studio Developer Command Prompt
cl /LD /Fe:myplugin.dll myplugin.cpp

# Using MinGW
g++ -shared -o myplugin.dll myplugin.cpp
```

3. **Install Plugin**:
```bash
# Copy to plugins directory or use install command
vaultshell install myplugin.dll

# Or copy manually to:
# %APPDATA%/VaultShell/plugins/
# or
# [VaultShell Directory]/plugins/
```

### Plugin Requirements
- Must export `plugin_init()` function
- Must export `plugin_get_commands()` function
- Must export command functions with signature: `int command_name(int argc, char* argv[])`
- Must have `DllMain` entry point

### Example Plugin: System Info
The included system info plugin provides these commands:
- `sysinfo` - Complete system overview
- `meminfo` - Memory usage information  
- `cpuinfo` - CPU and processor information
- `timeinfo` - Time and date information
- `osinfo` - Operating system details
- `procinfo` - Process information

## Configuration

VaultShell stores configuration in:
- **Windows**: `%APPDATA%\\VaultShell\\vaultshell.conf`

### Configuration Format
```ini
# VaultShell Configuration File
prompt=VaultShell> 
alias ll=ls
alias edit=notepad
var MYPATH=C:\\MyFiles
```

## Advanced Features

### Command Redirection
```bash
# Output redirection
echo "Hello" > output.txt
ls >> files.txt

# Input redirection (basic support)
sort < input.txt
```

### Background Execution
```bash
# Run command in background
notepad &
calc &
```

### Multiple Commands
```bash
# Chain commands
cd C:\\ && ls && pwd
```

## Troubleshooting

### Common Issues

1. **Plugin Won't Load**
   - Check that plugin exports required functions
   - Verify DLL is compiled for correct architecture (x64/x86)
   - Ensure all dependencies are available

2. **Commands Not Found**
   - Check PATH environment variable
   - Verify executable exists and has .exe extension

3. **Permission Errors**
   - Run as Administrator if needed
   - Check file/directory permissions

### Debug Information
```bash
# Check loaded plugins
plugins

# Find command location  
which mycommand

# Reload plugins after changes
reload
```

## Contributing

VaultShell is designed to be extended and improved. Key areas for contribution:
- New built-in commands
- Plugin system enhancements
- Cross-platform compatibility
- Performance improvements
- Documentation and examples

## License

VaultShell is released under the MIT License. See LICENSE file for details.

## Changelog

### v1.0.0
- Initial release with core shell functionality
- Plugin system with .vsh extension support
- Built-in commands and Windows integration
- Configuration management
- System information plugin example