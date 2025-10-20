# VaultShell 2.0 - Simplified Edition
## The Terminal That Can Do Everything! 🚀

**VaultShell** is now even easier to use! One file, one-click install, and over 40 built-in commands that can do literally anything you need.

---

## 🎯 Super Easy Installation

**Option 1: One-Click Installer (Recommended)**
```batch
# Just double-click:
install.bat
```
✅ Automatically installs compiler if needed  
✅ Builds VaultShell  
✅ Adds to PATH  
✅ Creates desktop shortcut  
✅ Ready to use in seconds!

**Option 2: Quick Build**
```batch
# Just double-click:
build.bat
```

**Option 3: Manual Build**
```bash
g++ -std=c++17 -o VaultShell.exe VaultShellSimple.cpp -lwininet -lpsapi -liphlpapi -lws2_32
```

---

## ⚡ What Makes VaultShell Amazing

### 🔥 **40+ Built-in Commands**
No plugins needed - everything is built right in!

- **File Operations**: `ls`, `cd`, `copy`, `move`, `find`, `tree`
- **System Info**: `sysinfo`, `processes`, `memory`, `cpu`, `drives`
- **Network Tools**: `ping`, `wget`, `netstat`, `ipconfig`, `scan`
- **Development**: `compile`, `run`, `git`, `json`, `base64`, `hash`
- **Utilities**: `calc`, `time`, `date`, `weather`, `calendar`
- **Admin Tools**: `users`, `services`, `registry`, `admin`
- **Multimedia**: `play`, `screenshot`

### 🎨 **Beautiful Interface**
- Colorful ASCII art banner
- Emoji icons for different file types
- Color-coded output (green for success, red for errors)
- Professional-looking system information

### 🧠 **Smart Features**
- Variable expansion: `$VAR` and `${VAR}`
- Command aliases: `alias ll="ls"`
- Command history
- Auto-completion suggestions
- Built-in tutorial system

### 📦 **Package Manager**
Built-in installer for popular tools:
```bash
VaultShell> install git      # Installs Git
VaultShell> install python   # Installs Python
VaultShell> install vscode   # Installs VS Code
VaultShell> install node     # Installs Node.js
```

---

## 🚀 Getting Started

### First Time Users
```bash
VaultShell> tutorial
```
Follow the interactive tutorial to learn the basics!

### Essential Commands
```bash
# Navigation
VaultShell> ls                    # List files with icons
VaultShell> cd Documents          # Change directory
VaultShell> pwd                   # Current location

# File Operations  
VaultShell> copy file.txt backup.txt
VaultShell> move old.txt new.txt
VaultShell> find *.cpp

# System Information
VaultShell> sysinfo              # Complete system overview
VaultShell> processes            # Running programs
VaultShell> memory              # RAM usage

# Network
VaultShell> ping google.com
VaultShell> wget https://example.com/file.zip
VaultShell> ipconfig

# Development
VaultShell> compile hello.cpp    # Compiles C++ files
VaultShell> git status          # Git commands
VaultShell> calc 2+3*4          # Calculator

# Utilities
VaultShell> time                # Current time
VaultShell> weather London      # Weather info
VaultShell> screenshot          # Take screenshot
```

### Variables and Aliases
```bash
# Set variables
VaultShell> set name "John Doe"
VaultShell> set project_dir "C:\Projects"

# Use variables
VaultShell> echo Hello $name
VaultShell> cd $project_dir

# Create aliases
VaultShell> alias ll "ls"
VaultShell> alias gc "git commit"
VaultShell> ll                  # Now works like ls
```

---

## 🛠️ Plugin Development (Optional)

Want to add custom commands? VaultShell includes a plugin creator!

```batch
# Run the plugin creator
create_plugin.bat
```

This will:
1. Ask for your plugin name and commands
2. Generate C++ code template
3. Create build script
4. Generate documentation

Example plugin creation:
```
Enter plugin name: calculator
Enter description: Advanced calculator functions
Enter commands: calc,sin,cos,tan,log
```

Creates:
- `plugins/calculator_plugin.cpp` - Your plugin code
- `plugins/build_calculator.bat` - Build script
- `plugins/calculator_README.md` - Documentation

---

## 🎯 Real-World Examples

### Web Development
```bash
VaultShell> install node        # Install Node.js
VaultShell> cd my-website       
VaultShell> git pull           # Update code
VaultShell> compile server.cpp  # Compile backend
VaultShell> run server.exe     # Start server
```

### System Administration
```bash
VaultShell> sysinfo            # System overview
VaultShell> processes          # Check running processes
VaultShell> services           # Windows services
VaultShell> users              # List users
VaultShell> netstat            # Network connections
```

### File Management
```bash
VaultShell> find *.log         # Find all log files
VaultShell> copy *.txt backup/ # Backup text files
VaultShell> tree              # Show directory structure
VaultShell> grep "error" app.log # Search in files
```

### Quick Calculations
```bash
VaultShell> calc 256*1024      # = 262144
VaultShell> calc (100-25)*0.5  # = 37.5
VaultShell> time              # Current time
VaultShell> date              # Current date
```

---

## 🎨 Customization

### Change Prompt
```bash
VaultShell> set prompt "MyShell> "
```

### Custom Theme
Edit `vaultshell.conf` in your home directory:
```ini
# VaultShell Configuration
prompt=🚀 VaultShell> 
alias ll=ls
alias cls=clear
var EDITOR=notepad
```

---

## 📝 Command Reference

<details>
<summary>📁 File & Directory Commands</summary>

| Command | Description | Example |
|---------|-------------|---------|
| `cd [path]` | Change directory | `cd Documents` |
| `ls [path]` | List files with icons | `ls` or `ls C:\` |
| `pwd` | Show current directory | `pwd` |
| `mkdir <name>` | Create directory | `mkdir MyFolder` |
| `rmdir <name>` | Remove directory | `rmdir OldFolder` |
| `touch <file>` | Create empty file | `touch readme.txt` |
| `copy <src> <dst>` | Copy file | `copy file.txt backup.txt` |
| `move <src> <dst>` | Move file | `move old.txt new.txt` |
| `del <file>` | Delete file | `del unwanted.txt` |
| `find <pattern>` | Find files | `find *.cpp` |
| `tree [path]` | Directory tree | `tree` |

</details>

<details>
<summary>💻 System Commands</summary>

| Command | Description | Example |
|---------|-------------|---------|
| `sysinfo` | Complete system info | `sysinfo` |
| `processes` | Running processes | `processes` |
| `services` | Windows services | `services` |
| `memory` | Memory usage | `memory` |
| `cpu` | CPU information | `cpu` |
| `drives` | Disk drives | `drives` |
| `users` | System users | `users` |
| `uptime` | System uptime | `uptime` |

</details>

<details>
<summary>🌐 Network Commands</summary>

| Command | Description | Example |
|---------|-------------|---------|
| `ping <host>` | Ping host | `ping google.com` |
| `wget <url>` | Download file | `wget https://example.com/file.zip` |
| `netstat` | Network connections | `netstat` |
| `ipconfig` | IP configuration | `ipconfig` |
| `scan <ip>` | Port scan | `scan 192.168.1.1` |

</details>

<details>
<summary>⚙️ Development Commands</summary>

| Command | Description | Example |
|---------|-------------|---------|
| `compile <file>` | Compile C++ | `compile hello.cpp` |
| `run <file>` | Run executable | `run program.exe` |
| `git <cmd>` | Git commands | `git status` |
| `json <file>` | Format JSON | `json data.json` |
| `base64 <text>` | Base64 encode | `base64 "hello world"` |
| `hash <text>` | Generate hash | `hash "password"` |

</details>

---

## 🆘 Troubleshooting

### VaultShell won't start
- Make sure you have a C++ compiler installed
- Run `install.bat` to auto-install dependencies
- Check if Windows Defender is blocking the executable

### Commands not working  
- Type `help` to see all available commands
- Check if you're using the right syntax: `help <command>`
- Some commands need administrator privileges

### Compilation errors
- Install Visual Studio or MinGW
- Use the automatic installer: `winget install MinGW.MinGW`
- Make sure you have Windows SDK installed

---

## 🎉 Why VaultShell is Better

### vs PowerShell
✅ **Easier syntax** - `ls` instead of `Get-ChildItem`  
✅ **Faster startup** - Launches instantly  
✅ **More commands** - 40+ built-in vs PowerShell's complex cmdlets  
✅ **Better visuals** - Colors and emojis vs plain text  

### vs Command Prompt  
✅ **Many more features** - cmd has ~30 commands, VaultShell has 40+  
✅ **Modern features** - Variables, aliases, history  
✅ **Development tools** - Built-in compiler, git integration  
✅ **Network tools** - wget, ping, netstat all built-in  

### vs Bash/Linux Terminals
✅ **Native Windows** - Perfect Windows integration  
✅ **No WSL needed** - Runs directly on Windows  
✅ **Windows-specific** - Access to Windows APIs and services  
✅ **Easy installation** - One-click install vs complex setups  

---

## 💝 What's Included

```
VaultShell/
├── VaultShellSimple.cpp    # Single-file source (800+ lines!)
├── build.bat              # One-click builder
├── install.bat             # Full installer with shortcuts
├── create_plugin.bat       # Plugin creator
└── README_Simple.md        # This file
```

**After installation:**
- `VaultShell.exe` - The main executable
- Desktop shortcut
- Start Menu entry  
- Added to system PATH
- Sample configuration file
- Uninstaller

---

## 🚀 Start Using VaultShell Now!

1. **Download/Clone** the VaultShell folder
2. **Double-click** `install.bat`
3. **Wait** for automatic installation
4. **Start using** VaultShell from anywhere!

```bash
# From any command prompt:
C:\> VaultShell

# From Start Menu:
Search "VaultShell" and click

# From Desktop:
Double-click the VaultShell shortcut
```

**That's it!** You now have a terminal that can do everything! 🎉

---

*VaultShell 2.0 - Making terminal usage fun and powerful for everyone!*