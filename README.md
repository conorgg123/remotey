# LlamaTime Desktop - Native Linux Desktop Application

A native Qt6-based desktop application for managing local LLM servers on Linux with enhanced security, monitoring, and remote access features.

## Features

### Core Features
- **Native Desktop Experience**: Built with Qt6 for a true native Linux desktop application
- **GPU Monitoring**: Real-time VRAM usage, temperature, and utilization monitoring
- **Model Management**: Import and manage GGUF models
- **Server Control**: Start/stop llama.cpp server with configurable parameters
- **Integration Support**: Generate configs for Cline, Continue.dev, Cursor, Aider, and Open WebUI
- **Terminal Output**: Live server logs with color-coded output
- **System Tray**: Minimize to system tray

### Security Features
- **API Key Authentication**: Enable API key protection for the server
- **IP Whitelist**: Restrict access to specific IP addresses/networks
- **Secure Configuration**: API keys stored encrypted in config file

### Remote Access
- **Tailscale Integration**: Secure remote access via Tailscale network
- **One-Click IP Copy**: Copy Tailscale IP for remote connections
- **Quick Start Guide**: Built-in instructions for Tailscale setup

### Monitoring & Analytics
- **Performance Graphs**: Real-time tokens/sec, GPU utilization, memory usage charts
- **Stats Dashboard**: At-a-glance metrics (total tokens, response time, uptime)
- **Connection Tracking**: Monitor active user connections with auto-disconnect
- **Model Information**: Display model details, VRAM usage, context window

### Additional Features
- **Quick Presets**: Daily Driver, Max Context, Speed Priority, Multi-User
- **Theme Support**: Dark, Light, Ocean, Forest themes
- **Keyboard Shortcuts**: Ctrl+Enter to start/stop server
- **Config Export/Import**: Save and load configurations
- **Changelog Viewer**: View version history and updates

## Building

### Prerequisites

```bash
sudo apt install qt6-base-dev qt6-tools-dev qt6-tools-dev-tools libqt6network6 libqt6opengl6-dev
```

### Build Steps

```bash
cd gui
mkdir build && cd build
cmake ..
make -j$(nproc)
```

The executable will be created at `gui/build/llama-desktop-server`

## Running

```bash
./gui/build/llama-desktop-server
```

Or use the provided run script:

```bash
./gui/run.sh
```

## Usage

### Starting the Server
1. Configure your model and parameters in the Configuration tab
2. Click "Start Server" to launch the llama.cpp server
3. Monitor GPU usage and server logs in real-time

### Security Configuration
1. Go to Configuration tab
2. Enable "API Key Authentication"
3. Click "Generate" to create a secure API key or enter your own
4. Optionally add IP whitelist entries (one per line)
5. Click "Save Config"

### Tailscale Remote Access
1. Install Tailscale on your server: `curl -fsSL https://tailscale.com/install.sh | sh`
2. Start Tailscale: `sudo systemctl start tailscaled`
3. In the app, enable "Tailscale Integration"
4. Click "Copy IP" to get your Tailscale address
5. Connect from any device on your Tailscale network

### Integration Configs
1. Start the server
2. Go to "Integrations" tab
3. Select your IDE/tool (Cline, Continue.dev, Cursor, Aider, Open WebUI)
4. Click "Copy Config" and paste into your IDE settings

## File Structure

```
gui/
├── CMakeLists.txt              # Build configuration
├── main.cpp                    # Application entry point
├── mainwindow.h/cpp            # Main window implementation
├── servermanager.h/cpp         # Server management (QProcess)
├── vrammonitor.h/cpp           # VRAM monitoring (nvidia-smi)
├── gpuinfo.h/cpp               # GPU info (nvidia-smi)
├── modeldownloader.h/cpp       # Model download manager
├── terminal.h/cpp              # Terminal widget with logs
├── config.h/cpp                # Configuration management
├── theme.h/cpp                 # Theme management system
├── connections.h/cpp           # Connection tracking panel
├── performancegraph.h/cpp      # Performance charts
├── statsdashboard.h/cpp        # Stats dashboard
├── modelinfo.h/cpp             # Model info panel
├── changelog.h/cpp             # Changelog viewer
├── run.sh                      # Build and run script
└── llama-desktop.desktop       # Desktop entry file
```

## Configuration File

Settings are stored in `config.json` in the application directory:

```json
{
  "model": "./models/Qwen3.5-35B-A3B-UD-Q4_K_XL.gguf",
  "n_gpu_layers": 99,
  "ctx_size": 65536,
  "api_key": "llama_1234567890...",
  "api_key_enabled": true,
  "ip_whitelist": ["192.168.1.0/24"],
  "tailscale_enabled": true,
  "tailscale_ip": "100.x.x.x",
  "theme": "DARK"
}
```

## Keyboard Shortcuts

| Shortcut | Action |
|----------|--------|
| Ctrl+Enter | Start/Stop Server |
| Ctrl+S | Save Configuration |
| Ctrl+R | Refresh Model List |

## License

