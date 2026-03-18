# Remotey - Comprehensive Feature Expansion Plan

> **Project**: Remotey (internally "LlamaTime Desktop")
> **Language**: C++17, Qt6
> **Platform**: Linux
> **Current Version**: 2.0.0
> **Date**: 2026-03-17

---

## 1. Project Context

### What Remotey Is Today
Remotey is a Qt6 C++ desktop application that manages a local `llama-server` process for running LLM inference. It provides GPU monitoring (NVIDIA/AMD/Intel), model file scanning, a terminal for server logs, integration config generation for coding tools (Cline, Continue, Cursor, Aider, Open WebUI), and a benchmark runner. The UI is a tabbed interface with hardcoded dark-mode styling and a command palette (Ctrl+K).

### What Remotey Needs to Become
A network-aware AI project management platform. Beyond running a local LLM server, it should:
- Allow multiple computers on a LAN to use the model server, with explicit device allocation controls
- Integrate with GitHub for managing project repos directly from the GUI
- Queue coding tasks to Cline (AI coding agent) with visible queue management and input-needed notifications
- Provide a live activity feed showing real-time events from all subsystems
- Send Discord webhook notifications for key events
- Offer enhanced model discovery from HuggingFace, LM Studio, direct URLs, and social media links
- Support detailed server presets for local-only, LAN, remote, and combined usage modes
- Use separate terminal views per subsystem instead of a single shared terminal

### Current File Inventory (Source Files Only)

| File | Lines | Role |
|------|-------|------|
| `main.cpp` | 110 | App entry, debug logging, display detection |
| `mainwindow.h` | 146 | Main window class declaration |
| `mainwindow.cpp` | 960 | Main window implementation, all UI setup |
| `servermanager.h` | 72 | Server process manager declaration |
| `servermanager.cpp` | 289 | Server process lifecycle, health checks, stats |
| `config.h` | 60 | Config + data struct declarations (ModelInfo, ServerConfig) |
| `config.cpp` | 158 | JSON config load/save |
| `gpuinfo.h` | 67 | GPU info manager + GpuInfo struct |
| `gpuinfo.cpp` | 249 | GPU detection via nvidia-smi, rocm-smi, lspci |
| `modelmanager.h` | 59 | Model scanner declaration |
| `modelmanager.cpp` | 245 | Directory scanning, metadata extraction |
| `terminal.h` | 64 | Terminal widget declaration |
| `terminal.cpp` | 219 | Log display, command input, color coding |
| `benchmarkwidget.h` | 94 | Benchmark widget declaration |
| `benchmarkwidget.cpp` | 398 | llama-bench runner, output parsing |
| `commandpalette.h` | 94 | Command palette declaration |
| `commandpalette.cpp` | ~200 | Fuzzy command search UI |
| `toastnotification.h` | 85 | Toast notification declaration |
| `toastnotification.cpp` | ~180 | Floating notification system |
| `theme.h` | 57 | Theme system declaration (8 themes) |
| `theme.cpp` | ~350 | Color definitions, stylesheet generation |
| `CMakeLists.txt` | 47 | Build config: Qt6 Core/Gui/Widgets/Network |

---

## 2. Phase 0: Bug Fixes

**Goal**: Stabilize the existing codebase before adding features. Every bug listed below has been confirmed by reading the source code.

**Estimated scope**: ~10 targeted edits across 4 files.

---

### Task 0.1: Emit `serverStarted` Signal

**File**: `servermanager.cpp`
**Line**: After line 91 (the `return true` at the end of `startServer()`)
**Problem**: The `serverStarted()` signal is declared in `servermanager.h:41` and connected in `mainwindow.cpp:620`, but it is never emitted anywhere in `servermanager.cpp`. This means `MainWindow::onServerStarted()` never fires — the Start button never disables, the Stop button never enables, and the status bar never updates to "Server Running".
**Fix**: Add `emit serverStarted();` after the process is confirmed started (after `waitForStarted` succeeds and `m_running` is set to true), at line 90 of `servermanager.cpp`, just before `return true;`.
**Verification**: Start a server, confirm the Stop button becomes enabled and status shows "Server Running".

---

### Task 0.2: Fix Double `serverStopped` Emission

**File**: `servermanager.cpp`
**Lines**: 94-125 (`stopServer()`) and 220-226 (`onProcessFinished()`)
**Problem**: `stopServer()` at line 124 emits `serverStopped()`. When it calls `m_process->kill()` at line 103, this triggers `onProcessFinished()` at line 220, which also emits `serverStopped()` at line 225. Result: double toast notification "Server stopped", double UI state update.
**Fix**: In `onProcessFinished()`, check `m_running` before emitting. If `m_running` is already `false` (set by `stopServer()` at line 99), skip the emit. Only emit `serverStopped()` in `onProcessFinished()` when the process exits unexpectedly (i.e., `m_running` was still `true`).
**Changed code**:
```cpp
void ServerManager::onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus) {
    Q_UNUSED(exitCode);
    Q_UNUSED(exitStatus);
    if (m_running) {  // Only emit if we didn't already stop via stopServer()
        m_running = false;
        emit serverStopped();
    }
}
```
**Verification**: Stop the server, confirm only one "Server stopped" toast appears.

---

### Task 0.3: Fix `scanError` / `scanComplete` Infinite Recursion

**File**: `modelmanager.h` and `modelmanager.cpp`
**Problem**: In `modelmanager.h:47`, `scanError(const QString&)` is declared as a private slot. In `modelmanager.h:39-41`, there are signals including `modelsScanned`. In `modelmanager.cpp:241-244`, the slot implementation does `emit scanError(error)` — but since the slot and signal have the same name `scanError`, this calls itself recursively until stack overflow. Same issue pattern with `scanComplete()` at line 236-238, which emits `modelsScanned` (not recursive itself, but `scanModels()` at line 97 also emits `modelsScanned`, causing double emission).
**Fix**: Rename the private slots to avoid name collision:
- `scanError(const QString&)` slot → `handleScanError(const QString&)`
- `scanComplete()` slot → `handleScanComplete()`
- `scanProgress(int, int)` slot → `handleScanProgress(int, int)`
- Update all references in the `.cpp` file
- Remove the duplicate `emit modelsScanned(m_models)` from `handleScanComplete()` since `scanModels()` already emits it at line 97
**Verification**: Scan a models directory, confirm no crash and models list populates once (not twice).

---

### Task 0.4: Fix `refreshGpuInfo` Re-entrant Guard

**File**: `gpuinfo.cpp`
**Lines**: 24-58 (`detectGpus()`) and 238-248 (`refreshGpuInfo()`)
**Problem**: `refreshGpuInfo()` at line 240 sets `m_refreshing = 1`, then at line 242 calls `detectGpus()`. But `detectGpus()` at line 25 checks `if (m_refreshing) return m_gpus` — since `refreshGpuInfo` just set it to 1, `detectGpus()` immediately returns stale data. The re-entrant guard in `detectGpus()` defeats the purpose when called from `refreshGpuInfo()`.
**Fix**: Remove the re-entrant guard from `detectGpus()` entirely. Keep only the guard in `refreshGpuInfo()`. The guard's purpose is to prevent overlapping refreshes from the timer — `detectGpus()` itself doesn't need one since it's synchronous (uses `waitForFinished`).
**Changed code in `detectGpus()`**: Remove lines 25-26 (`if (m_refreshing) return m_gpus; m_refreshing = 1;`) and the corresponding `m_refreshing = 0;` lines (34, 43, 52, 57).
**Changed code in `refreshGpuInfo()`**: Keep the guard. After calling `detectGpus()`, don't reassign `m_gpus` (since `detectGpus()` already updates it internally).
**Verification**: Watch the VRAM display in the top bar — it should update every 5 seconds with current values.

---

### Task 0.5: Fix QNetworkAccessManager Leak in `checkServerHealth`

**File**: `mainwindow.cpp`
**Line**: 949
**Problem**: `MainWindow::checkServerHealth()` is called every 10 seconds by `m_healthTimer`. Each call does `new QNetworkAccessManager(this)` — a new instance is created and never deleted. After 1 hour, 360 QNetworkAccessManager objects are leaked (parented to MainWindow, so they're only cleaned up on app close).
**Fix**: Add a member `QNetworkAccessManager* m_networkManager` to `MainWindow`. Initialize it once in the constructor. Use it in `checkServerHealth()` instead of creating a new one each time.
**Files changed**: `mainwindow.h` (add member), `mainwindow.cpp` (initialize in constructor, use in `checkServerHealth`).
**Verification**: Run the app for several minutes, confirm memory usage stays stable (check with `htop` or similar).

---

### Task 0.6: Fix QProcess Leak on Server Restart

**File**: `servermanager.cpp`
**Line**: 39
**Problem**: `startServer()` does `m_process = new QProcess(this)` without checking if `m_process` already exists. If the server is stopped and started again, the old QProcess object is orphaned (still parented to `this`, so it won't be deleted until ServerManager is destroyed, but it's still a waste).
**Fix**: Before creating a new QProcess, delete the old one if it exists:
```cpp
if (m_process) {
    m_process->disconnect();
    m_process->deleteLater();
    m_process = nullptr;
}
m_process = new QProcess(this);
```
**Verification**: Start/stop the server multiple times, confirm no process accumulation.

---

### Task 0.7: Fix AMD GPU Regex Capture Group

**File**: `gpuinfo.cpp`
**Line**: 183-189
**Problem**: The regex `"AMD.*?(?=\\s*\\()"` uses a lookahead `(?=...)` but has no capturing group `(...)`. The code then calls `nameMatch.captured(1)`, which returns an empty string because there is no group 1. Should use `captured(0)` (the full match).
**Fix**: Change line 189 from `gpu.name = nameMatch.captured(1).trimmed();` to `gpu.name = nameMatch.captured(0).trimmed();`.
**Verification**: On a system with an AMD GPU, confirm the GPU name displays correctly.

---

### Task 0.8: Fix Intel GPU Hardcoded PCI Address

**File**: `gpuinfo.cpp`
**Line**: 208
**Problem**: `lspci -v -s 02:00.0` hardcodes PCI slot `02:00.0`. Intel GPUs (especially integrated ones) are typically at `00:02.0`, and discrete Intel Arc GPUs can be at various slots.
**Fix**: Replace with a two-step approach:
1. Run `lspci -D` and grep for "VGA\|3D\|Display" to find all GPU PCI addresses
2. For each match containing "Intel", run `lspci -v -s <address>` to get details
**Verification**: On a system with an Intel GPU, confirm detection works regardless of PCI slot.

---

### Task 0.9: Encrypt API Key in Config

**File**: `config.cpp`
**Lines**: 54 (load) and 94 (save)
**Problem**: The README claims "API keys stored encrypted in config file" but `config.cpp` reads/writes `apiKey` as a plain JSON string. Anyone reading `~/.config/LlamaTime/config.json` can see the key.
**Fix**: Use a simple symmetric encryption scheme:
- On save: XOR the API key with a machine-specific key derived from `QSysInfo::machineUniqueId()` + a salt, then Base64-encode the result
- On load: Base64-decode, then XOR to recover the plaintext
- Store as `"apiKey_encrypted": "base64..."` in the JSON
- This isn't military-grade encryption, but it prevents casual reading and matches the README's claim
**Verification**: Save a config with an API key, read the JSON file directly, confirm the key is not plaintext.

---

### Task 0.10: Guard `waitForServerReady` Timer

**File**: `servermanager.cpp`
**Lines**: 82-89
**Problem**: `QTimer::singleShot(30000, this, [this]() { ... })` captures `this` and fires 30 seconds later. If the server is stopped and restarted within that window, the lambda fires against a potentially inconsistent state. Also, it creates a new `m_networkManager` each time at line 159.
**Fix**:
1. Store the singleShot timer and cancel it in `stopServer()`
2. Move `m_networkManager` creation to the constructor (same fix as Task 0.5 for ServerManager's own QNAM)
3. Add a generation counter: increment on each `startServer()`, capture it in the lambda, and skip execution if the counter has changed
**Verification**: Start server, immediately stop it, wait 30 seconds — confirm no error toast or crash.

---

## 3. Phase 1: Remove Benchmark + Multi-Terminal System

**Goal**: Remove the unused benchmark feature and replace the single terminal with a multi-tab terminal that separates output by subsystem. This is foundational for later phases which each produce their own terminal output.

---

### Task 1.1: Delete Benchmark Files

**Files to delete**: `benchmarkwidget.h`, `benchmarkwidget.cpp`
**Action**: Remove both files from the filesystem and from version control.

---

### Task 1.2: Remove Benchmark from CMakeLists.txt

**File**: `CMakeLists.txt`
**Current lines 18-19**: `benchmarkwidget.cpp` in SOURCES, `benchmarkwidget.h` in HEADERS
**Action**: Remove both entries from the `set(SOURCES ...)` and `set(HEADERS ...)` lists.

---

### Task 1.3: Remove Benchmark from MainWindow Header

**File**: `mainwindow.h`
**Changes**:
1. Remove `#include "benchmarkwidget.h"` (line 26)
2. Remove all benchmark-related method declarations:
   - `void onBenchmarkStarted();` (line 57)
   - `void onBenchmarkComplete(const QList<BenchmarkResult>& results);` (line 58)
   - `void onBenchmarkError(const QString& error);` (line 59)
3. Remove benchmark member variables:
   - `BenchmarkWidget* m_benchmarkWidget;` (line 118)
   - `QWidget* m_benchmarkTab;` (line 125)

---

### Task 1.4: Remove Benchmark from MainWindow Implementation

**File**: `mainwindow.cpp`
**Changes**:
1. Remove `#include "benchmarkwidget.h"` (line 8)
2. Remove benchmark widget creation in constructor (lines 118-119): `m_benchmarkWidget = new BenchmarkWidget(this);`
3. Remove benchmark tab creation in `setupUI()` (lines 213-217): the `m_benchmarkTab` widget and `m_tabWidget->addTab(m_benchmarkTab, "Benchmark")`
4. Remove benchmark signal connections in `setupConnections()` (lines 635-637): the three `connect(m_benchmarkWidget, ...)` calls
5. Remove benchmark handler implementations (lines 928-939): `onBenchmarkStarted()`, `onBenchmarkComplete()`, `onBenchmarkError()`
6. Update tab indices in `onCommandExecuted()` (lines 900-914): After removing the benchmark tab at index 3, the "integrations" tab moves from index 4 to index 3. Update all `m_tabWidget->setCurrentIndex(...)` calls
7. Remove the benchmark command from `onCommandExecuted()` (line 909): the `commandId == "benchmark"` branch
8. Remove `m_benchmarkWidget` initialization in constructor's initializer list (line 59)

---

### Task 1.5: Remove Benchmark from Command Palette

**File**: `commandpalette.cpp`
**Action**: In `populateCommands()`, remove the benchmark command entry (the one with `id = "benchmark"`).

---

### Task 1.6: Create MultiTerminal Widget

**New files**: `multiterminal.h`, `multiterminal.cpp`

**Purpose**: A container widget that holds a `QTabWidget` of `Terminal` instances. Each tab represents a different subsystem's output. This replaces the single `m_terminalWidget` in MainWindow.

**Class declaration** (`multiterminal.h`):
```cpp
class MultiTerminal : public QWidget {
    Q_OBJECT
public:
    explicit MultiTerminal(QWidget *parent = nullptr);
    ~MultiTerminal();

    // Access individual terminals by name
    Terminal* serverTerminal() const;
    Terminal* githubTerminal() const;
    Terminal* clineTerminal() const;
    Terminal* networkTerminal() const;

    // Add a named terminal tab
    Terminal* addTerminal(const QString& name, const QString& icon);

    // Get terminal by tab index
    Terminal* terminalAt(int index) const;

    // Switch to a specific tab
    void setActiveTerminal(const QString& name);

private:
    void setupUI();
    QTabWidget* m_tabWidget;
    QMap<QString, Terminal*> m_terminals;
};
```

**Implementation details** (`multiterminal.cpp`):
- Constructor creates 4 default terminals: "Server", "GitHub", "Cline", "Network"
- Each Terminal instance is created with `new Terminal(this)` — reusing the existing Terminal class unchanged
- Tabs are styled consistently with the app theme
- `addTerminal()` allows future phases to add more tabs dynamically
- Tab bar styling matches the existing dark theme (surface color background, text color labels)

---

### Task 1.7: Add MultiTerminal to CMakeLists.txt

**File**: `CMakeLists.txt`
**Action**: Add `multiterminal.cpp` to SOURCES and `multiterminal.h` to HEADERS.

---

### Task 1.8: Integrate MultiTerminal into MainWindow

**File**: `mainwindow.h`
**Changes**:
1. Add `#include "multiterminal.h"`
2. Replace `Terminal* m_terminalWidget;` with `MultiTerminal* m_multiTerminal;`
3. Remove `QWidget* m_terminalTab;` (the MultiTerminal IS the tab content)

**File**: `mainwindow.cpp`
**Changes**:
1. In constructor: Replace `m_terminalWidget = new Terminal(this);` with `m_multiTerminal = new MultiTerminal(this);`
2. In `setupUI()`: Replace the terminal tab creation block to use `m_multiTerminal` directly as the tab widget content
3. In `setupConnections()`: Change `connect(m_serverManager, &ServerManager::logsUpdated, m_terminalWidget, &Terminal::appendOutput);` to `connect(m_serverManager, &ServerManager::logsUpdated, m_multiTerminal->serverTerminal(), &Terminal::appendOutput);`
4. Update all other references from `m_terminalWidget` to `m_multiTerminal->serverTerminal()` where direct terminal access is needed

**Verification**: Start the server, confirm logs appear in the "Server" terminal tab. Switch between terminal tabs. Confirm the other tabs exist but are empty (they'll be populated in later phases).

---

## 4. Phase 2: Enhanced Server Parameter Presets

**Goal**: Replace the current freeform server configuration with a preset system that offers curated configurations for different usage modes (local-only, LAN server, remote access, combined). Each preset controls network binding, authentication requirements, resource limits, and connection restrictions.

---

### Task 2.1: Define ServerPreset Data Structure

**File**: `config.h`
**Action**: Add a new struct:
```cpp
struct ServerPreset {
    QString name;                  // Display name ("Local Only", "LAN Server", etc.)
    QString description;           // One-line description of when to use this preset
    QString id;                    // Unique identifier ("local", "lan", "remote", "combined")

    // Network binding
    QString host;                  // "127.0.0.1" for local, "0.0.0.0" for network
    int port;                      // Default 8080

    // Authentication
    bool apiAuthRequired;          // Whether API key is mandatory (vs optional)
    bool requireApiKeyForLocal;    // Whether localhost requests also need the key

    // Resource limits
    int maxConcurrentRequests;     // 0 = unlimited
    int maxContextSize;            // Maximum context window
    int defaultGpuLayers;          // Default GPU offload layers
    int defaultThreads;            // Default CPU threads

    // Connection restrictions
    bool allowLanAccess;           // Accept connections from LAN IPs
    bool allowRemoteAccess;        // Accept connections from non-LAN IPs
    bool tailscaleOnly;            // If remote enabled, restrict to Tailscale IPs only
    QStringList allowedSubnets;    // CIDR notation, e.g., "192.168.1.0/24"
};
```

---

### Task 2.2: Create PresetManager Class

**New files**: `presetmanager.h`, `presetmanager.cpp`

**Purpose**: Manages the four built-in presets and any user-created custom presets. Provides methods to apply a preset (which updates ServerConfig and restarts the server if running).

**Built-in presets**:

| Preset | host | port | authRequired | allowLan | allowRemote | tailscaleOnly | description |
|--------|------|------|-------------|----------|-------------|---------------|-------------|
| **Local Only** | `127.0.0.1` | 8080 | No | No | No | No | "Single machine use. Server only accepts connections from localhost." |
| **LAN Server** | `0.0.0.0` | 8080 | Yes | Yes | No | No | "Serve models to devices on your local network. API key required." |
| **Remote Access** | `0.0.0.0` | 8080 | Yes | Yes | Yes | Yes | "Secure remote access via Tailscale. API key required." |
| **Combined** | `0.0.0.0` | 8080 | Yes | Yes | Yes | No | "Full access: local, LAN, and remote. API key required. Use IP whitelist for security." |

**Class interface**:
```cpp
class PresetManager : public QObject {
    Q_OBJECT
public:
    explicit PresetManager(QObject *parent = nullptr);

    QList<ServerPreset> builtInPresets() const;
    QList<ServerPreset> customPresets() const;
    QList<ServerPreset> allPresets() const;

    ServerPreset preset(const QString& id) const;
    ServerPreset activePreset() const;
    void setActivePreset(const QString& id);

    void addCustomPreset(const ServerPreset& preset);
    void removeCustomPreset(const QString& id);
    void updateCustomPreset(const ServerPreset& preset);

    // Serialize/deserialize for config.json
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& json);

signals:
    void activePresetChanged(const ServerPreset& preset);
    void presetsChanged();
};
```

---

### Task 2.3: Modify ServerManager to Accept Presets

**File**: `servermanager.h`
**Changes**:
1. Change `startServer(const QString& modelPath, int nGpuLayers, int ctxSize, int threads)` signature to `startServer(const QString& modelPath, const ServerPreset& preset)`
2. Add `m_activePreset` member to track current preset
3. Update the `--host` argument in `startServer()` to use `preset.host` instead of hardcoded `"127.0.0.1"`
4. Update `--port` to use `preset.port` instead of hardcoded `"8080"`

**File**: `servermanager.cpp`
**Changes**: In `startServer()`, build the argument list from the preset:
```cpp
args << "--host" << preset.host;
args << "--port" << QString::number(preset.port);
args << "-ngl" << QString::number(preset.defaultGpuLayers);
args << "-c" << QString::number(preset.maxContextSize);
args << "-t" << QString::number(preset.defaultThreads);
if (preset.maxConcurrentRequests > 0) {
    args << "--parallel" << QString::number(preset.maxConcurrentRequests);
}
```

---

### Task 2.4: Add Preset Selector to Configuration Tab

**File**: `mainwindow.cpp`, in `createConfigTab()`
**Changes**:
1. Add a `QComboBox* m_presetSelector` at the top of the config tab, above the Model Selection group
2. Populate it with preset names from `PresetManager::allPresets()`
3. When a preset is selected, auto-fill the GPU layers, context size, threads, and API key checkbox from the preset's defaults
4. Show a description label below the combo box explaining the selected preset
5. Add a "Scope Activity" section below the preset selector showing which connection types are allowed (local/LAN/remote indicators with colored dots)

**File**: `mainwindow.h`
**Changes**: Add `PresetManager* m_presetManager;` and `QComboBox* m_presetSelector;` members.

---

### Task 2.5: Update Config Schema for Presets

**File**: `config.h` and `config.cpp`
**Changes**:
1. Add `QString activePresetId;` to `ServerConfig`
2. Add `QList<ServerPreset> customPresets;` to the Config class
3. In `loadFromFile()`: Read `"activePreset"` string and `"customPresets"` array from JSON
4. In `saveToFile()`: Write `"activePreset"` and `"customPresets"` to JSON

---

### Task 2.6: Update MainWindow `startServer()` to Use Presets

**File**: `mainwindow.cpp`
**Changes**: In `startServer()`, instead of passing individual spin box values, construct or retrieve the active preset and pass it to `m_serverManager->startServer(modelPath, preset)`.

**Verification**: Select "LAN Server" preset, start the server, confirm it binds to `0.0.0.0` (check with `ss -tlnp | grep 8080`). Select "Local Only", restart, confirm it binds to `127.0.0.1`.

---

## 5. Phase 3: Device Allocation & Network Communication

**Goal**: Enable the host machine to discover and manage devices on the local network. Devices can be allocated permission to use the LLM server. Communication uses WebSockets for persistent connections and UDP broadcast for discovery.

---

### Task 3.1: Add Qt6::WebSockets Dependency

**File**: `CMakeLists.txt`
**Changes**:
1. Add `WebSockets` to the `find_package(Qt6 REQUIRED COMPONENTS ...)` line
2. Add `Qt6::WebSockets` to `target_link_libraries`

**System dependency**: User may need to install `qt6-websockets-dev` (Ubuntu/Debian) or equivalent.

---

### Task 3.2: Define Device Data Structure

**File**: `config.h`
**Action**: Add:
```cpp
struct DeviceInfo {
    QString id;              // UUID, generated on first connection
    QString name;            // Hostname of the device
    QString ipAddress;       // IP address
    quint16 port;            // Port for WebSocket connection back to device
    bool isLocal;            // true if this is the host machine itself
    bool isAllocated;        // true if allowed to use the model server
    bool isConnected;        // true if currently connected via WebSocket
    qint64 lastSeen;         // Unix timestamp of last heartbeat
    double cpuUsage;         // CPU usage % reported by device
    double memoryUsage;      // Memory usage % reported by device
    int activeRequests;      // Number of active inference requests from this device
    QString currentTask;     // What the device is currently doing (if known)
};

struct DeviceConfig {
    QList<QString> allocatedDeviceIds;  // UUIDs of allocated devices
    quint16 discoveryPort;              // UDP broadcast port, default 8082
    quint16 websocketPort;              // WebSocket server port, default 8081
    bool localAllocated;                // Whether the host machine itself is allocated
    bool autoAllocate;                  // Automatically allocate new devices on discovery
};
```

---

### Task 3.3: Create DeviceManager Class

**New files**: `devicemanager.h`, `devicemanager.cpp`

**Purpose**: Manages device discovery, WebSocket connections, allocation, and status tracking.

**Network architecture**:
1. **Discovery** (UDP, port 8082):
   - Host broadcasts a JSON beacon every 5 seconds: `{"type":"remotey-host","name":"<hostname>","wsPort":8081,"version":"3.0.0"}`
   - Devices listening on port 8082 discover the host and initiate WebSocket connections
   - Uses `QUdpSocket` for broadcast
2. **Communication** (WebSocket, port 8081):
   - Host runs a `QWebSocketServer` accepting device connections
   - Devices connect with a WebSocket client
   - All messages are JSON objects with a `"type"` field
   - Message types: `"heartbeat"`, `"allocate_request"`, `"allocate_response"`, `"project_submit"`, `"status_update"`, `"input_needed"`
3. **Authentication**: Devices must send the server's API key in the WebSocket handshake as a query parameter or in the first message. Unauthenticated connections are rejected.

**Class interface**:
```cpp
class DeviceManager : public QObject {
    Q_OBJECT
public:
    explicit DeviceManager(QObject *parent = nullptr);
    ~DeviceManager();

    // Discovery
    void startDiscovery(quint16 udpPort = 8082, quint16 wsPort = 8081);
    void stopDiscovery();
    bool isDiscoveryActive() const;

    // Device management
    QList<DeviceInfo> allDevices() const;
    QList<DeviceInfo> allocatedDevices() const;
    QList<DeviceInfo> connectedDevices() const;
    DeviceInfo device(const QString& id) const;

    // Allocation
    void allocateDevice(const QString& id);
    void deallocateDevice(const QString& id);
    void setAutoAllocate(bool enabled);
    bool isAllocated(const QString& id) const;

    // Messaging
    void sendToDevice(const QString& id, const QJsonObject& message);
    void broadcastToAllocated(const QJsonObject& message);

    // Auth
    void setApiKey(const QString& key);

    // Serialization
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& json);

signals:
    void deviceDiscovered(const DeviceInfo& device);
    void deviceConnected(const DeviceInfo& device);
    void deviceDisconnected(const QString& id);
    void deviceStatusChanged(const DeviceInfo& device);
    void allocationChanged(const QString& id, bool allocated);
    void messageReceived(const QString& deviceId, const QJsonObject& message);
    void logMessage(const QString& message);  // Route to Network terminal

private slots:
    void onNewConnection();
    void onDeviceMessage(const QString& message);
    void onDeviceDisconnected();
    void sendBroadcast();
    void processHeartbeats();

private:
    QWebSocketServer* m_wsServer;
    QUdpSocket* m_udpSocket;
    QTimer* m_broadcastTimer;
    QTimer* m_heartbeatTimer;
    QMap<QString, QWebSocket*> m_connections;  // deviceId -> socket
    QMap<QString, DeviceInfo> m_devices;
    QStringList m_allocatedIds;
    QString m_apiKey;
    bool m_autoAllocate;
};
```

**Heartbeat protocol**: Each connected device sends a heartbeat every 10 seconds with CPU/memory stats. If no heartbeat is received for 30 seconds, the device is marked disconnected. After 5 minutes of no heartbeat, the device is removed from the list.

---

### Task 3.4: Create DeviceWidget UI

**New files**: `devicewidget.h`, `devicewidget.cpp`

**Purpose**: A panel (used as a tab in the main window) showing all discovered devices with allocation controls and status information.

**Layout**:
```
+--------------------------------------------------+
| Devices                           [Start Discovery] |
+--------------------------------------------------+
| [x] Auto-allocate new devices                      |
+--------------------------------------------------+
| DEVICE LIST (QTableWidget)                          |
| ┌──────────┬────────────┬────────┬───────┬───────┐ |
| │ Name     │ IP Address │ Status │ Usage │ Alloc │ |
| ├──────────┼────────────┼────────┼───────┼───────┤ |
| │ my-pc    │ (local)    │ ● On   │ 45%   │ [✓]   │ |
| │ laptop   │ 192.168.1.5│ ● On   │ 12%   │ [✓]   │ |
| │ workst.. │ 192.168.1.8│ ○ Off  │ --    │ [ ]   │ |
| └──────────┴────────────┴────────┴───────┴───────┘ |
+--------------------------------------------------+
| Selected: laptop                                    |
| Requests: 3 active | Last seen: 2s ago             |
| Current task: Cline project "auth-refactor"         |
+--------------------------------------------------+
```

**Widgets**:
- `QTableWidget` with columns: Name, IP, Status (connected indicator), Usage (CPU%), Allocation (checkbox)
- Status detail panel below the table for the selected device
- "Start/Stop Discovery" toggle button
- "Auto-allocate" checkbox
- Allocation checkboxes in the table trigger `DeviceManager::allocateDevice/deallocateDevice`

---

### Task 3.5: Add DeviceManager to CMakeLists.txt

Add `devicemanager.cpp`, `devicemanager.h`, `devicewidget.cpp`, `devicewidget.h` to CMakeLists.txt.

---

### Task 3.6: Integrate Devices into MainWindow

**File**: `mainwindow.h` and `mainwindow.cpp`
**Changes**:
1. Add `DeviceManager* m_deviceManager;` and `DeviceWidget* m_deviceWidget;` members
2. Create DeviceManager in constructor, pass API key from config
3. Add "Devices" tab to the tab widget
4. Connect `DeviceManager::logMessage` to `m_multiTerminal->networkTerminal()->appendOutput()`
5. Connect `DeviceManager::deviceDiscovered/Connected/Disconnected` to toast notifications
6. Load/save device config in `loadConfig()`/`saveConfig()`

**Verification**: Start the app, enable discovery, confirm UDP broadcast is sent (check with `tcpdump -i any port 8082`). On a second machine on the same LAN running a WebSocket client, connect to port 8081 and confirm the device appears in the list.

---

## 6. Phase 4: GitHub Integration

**Goal**: Allow users to manage Git repositories directly from the GUI — clone, pull, push, and check status. Uses the `git` CLI via QProcess to match the codebase's existing subprocess pattern.

---

### Task 4.1: Define GitHub Config Structure

**File**: `config.h`
**Action**: Add:
```cpp
struct GitHubConfig {
    QStringList trackedRepoPaths;     // Absolute paths to tracked repos
    QString defaultCloneDir;          // Where to clone new repos, default "~/projects"
};
```

---

### Task 4.2: Create GitHubManager Class

**New files**: `githubmanager.h`, `githubmanager.cpp`

**Purpose**: Executes git operations via QProcess and tracks repository state.

**Class interface**:
```cpp
struct RepoInfo {
    QString path;             // Absolute path to repo root
    QString name;             // Directory name
    QString remoteUrl;        // Origin remote URL
    QString currentBranch;    // Current branch name
    QString lastCommitHash;   // Short hash of HEAD
    QString lastCommitMessage;// Subject line of HEAD commit
    QString lastCommitDate;   // Date of HEAD commit
    int uncommittedFiles;     // Number of modified/untracked files
    int commitsAhead;         // Commits ahead of remote
    int commitsBehind;        // Commits behind remote
    bool hasConflicts;        // Merge conflict state
    enum Status { Clean, Modified, Ahead, Behind, Diverged, Conflict, Unknown };
    Status status;
};

class GitHubManager : public QObject {
    Q_OBJECT
public:
    explicit GitHubManager(QObject *parent = nullptr);
    ~GitHubManager();

    // Repository operations (all async via QProcess)
    void cloneRepo(const QString& url, const QString& targetDir);
    void pullRepo(const QString& repoPath);
    void pushRepo(const QString& repoPath);
    void fetchRepo(const QString& repoPath);
    void getStatus(const QString& repoPath);
    void getRepoInfo(const QString& repoPath);

    // Tracking
    void addTrackedRepo(const QString& path);
    void removeTrackedRepo(const QString& path);
    QList<RepoInfo> trackedRepos() const;

    // Refresh all tracked repos
    void refreshAll();

    // Serialization
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& json);

signals:
    void cloneStarted(const QString& url);
    void cloneComplete(const QString& path);
    void cloneError(const QString& url, const QString& error);
    void cloneProgress(const QString& url, const QString& progressLine);

    void pullComplete(const QString& path);
    void pullError(const QString& path, const QString& error);
    void pushComplete(const QString& path);
    void pushError(const QString& path, const QString& error);
    void fetchComplete(const QString& path);

    void statusUpdated(const RepoInfo& info);
    void repoInfoUpdated(const RepoInfo& info);
    void reposChanged();

    void outputReceived(const QString& output);  // Route to GitHub terminal

private:
    void runGitCommand(const QString& repoPath, const QStringList& args,
                       const QString& operationName);
    void parseStatusOutput(const QString& repoPath, const QString& output);
    void parseLogOutput(const QString& repoPath, const QString& output);

    QMap<QString, RepoInfo> m_repos;
    QList<QProcess*> m_activeProcesses;
    QString m_defaultCloneDir;
};
```

**Implementation notes**:
- Each git operation spawns a new QProcess. Multiple operations can run in parallel (e.g., fetching multiple repos simultaneously).
- `getStatus()` runs: `git -C <path> status --porcelain --branch` and parses the output to determine branch, ahead/behind counts, and modified files.
- `getRepoInfo()` runs: `git -C <path> log -1 --format="%h|%s|%ci"` and `git -C <path> remote get-url origin`.
- `cloneRepo()` runs: `git clone <url> <targetDir>` and emits progress by capturing stderr (git writes progress to stderr).
- All output lines are emitted via `outputReceived()` for routing to the GitHub terminal tab.
- Processes are cleaned up on finish using `deleteLater()`.

---

### Task 4.3: Create GitHubWidget UI

**New files**: `githubwidget.h`, `githubwidget.cpp`

**Layout**:
```
+--------------------------------------------------+
| GitHub Repositories                    [Refresh All] |
+--------------------------------------------------+
| Clone: [https://github.com/...________] [Clone]    |
+--------------------------------------------------+
| REPO LIST (QTableWidget)                            |
| ┌────────────┬──────────┬────────┬────────┬──────┐ |
| │ Repository │ Branch   │ Status │ Behind │ Acts │ |
| ├────────────┼──────────┼────────┼────────┼──────┤ |
| │ my-project │ main     │ ● Clean│ 0      │ ⬇⬆🔄│ |
| │ api-server │ feature  │ ● Mod  │ 3      │ ⬇⬆🔄│ |
| └────────────┴──────────┴────────┴────────┴──────┘ |
+--------------------------------------------------+
| Selected: my-project                                |
| Path: /home/user/projects/my-project                |
| Remote: https://github.com/user/my-project.git      |
| Last commit: abc1234 "Add auth middleware" (2h ago)  |
| 0 uncommitted files | 0 ahead | 0 behind            |
+--------------------------------------------------+
```

**Actions column**: Each row has Pull (down arrow), Push (up arrow), and Refresh (sync) icon buttons.
**Context menu**: Right-click a repo for: Open in Terminal, Remove from Tracked, Copy Path.
**Clone input**: URL text field + Clone button. Shows progress in the GitHub terminal tab.
**Status colors**: Green dot = clean, Yellow = modified, Red = conflicts, Blue = ahead/behind.

---

### Task 4.4: Add to CMakeLists.txt and MainWindow

**CMakeLists.txt**: Add `githubmanager.cpp/h`, `githubwidget.cpp/h`.
**mainwindow.h**: Add `GitHubManager* m_githubManager;`, `GitHubWidget* m_githubWidget;`.
**mainwindow.cpp**:
1. Create GitHubManager in constructor
2. Add "GitHub" tab
3. Connect `GitHubManager::outputReceived` to `m_multiTerminal->githubTerminal()->appendOutput()`
4. Connect status/error signals to toast notifications
5. Load/save tracked repos in config

**Verification**: Add a local git repo path via the UI. Confirm branch, status, and last commit info display correctly. Click Pull, confirm output appears in GitHub terminal tab.

---

## 7. Phase 5: Cline Integration Queue

**Goal**: Enable users to submit coding projects that are queued and executed sequentially by the Cline AI coding agent. The queue is visible, projects can be submitted from network devices, and notifications fire when Cline needs manual input.

---

### Task 5.1: Define Cline Data Structures

**File**: `config.h`
**Action**: Add:
```cpp
struct ClineProject {
    QString id;                // UUID (generated with QUuid::createUuid())
    QString name;              // Project name
    QString description;       // What Cline should build/do
    QString repoPath;          // Target directory for the project
    QString sourceDeviceId;    // Which device submitted it (empty = local)
    QString sourceDeviceName;  // Human-readable device name
    QDateTime submittedAt;     // When it was submitted
    QDateTime startedAt;       // When Cline started working on it
    QDateTime completedAt;     // When Cline finished

    enum Status { Queued, Running, NeedsInput, Completed, Failed, Cancelled };
    Status status;

    QString clineOutput;       // Accumulated stdout/stderr from Cline
    bool needsManualInput;     // Whether Cline is waiting for user input
    QString inputPrompt;       // The question Cline is asking (extracted from output)
    QString userResponse;      // The response the user provided
};

struct ClineConfig {
    QString clineCommand;       // Path to cline binary, default "cline"
    QString projectsDir;        // Root directory for new projects, default "~/projects"
    QList<ClineProject> persistedQueue;  // Saved queue state for crash recovery
    QStringList inputPatterns;  // Regex patterns that indicate Cline needs input
};
```

---

### Task 5.2: Create ClineManager Class

**New files**: `clinemanager.h`, `clinemanager.cpp`

**Purpose**: Manages the project queue and the Cline subprocess lifecycle.

**Class interface**:
```cpp
class ClineManager : public QObject {
    Q_OBJECT
public:
    explicit ClineManager(QObject *parent = nullptr);
    ~ClineManager();

    // Queue management
    void enqueueProject(const ClineProject& project);
    void removeFromQueue(const QString& id);
    void moveInQueue(int fromIndex, int toIndex);  // Reorder
    void cancelProject(const QString& id);
    void clearCompleted();

    // Execution
    void startNext();              // Start the next queued project
    void stopCurrent();            // Kill current Cline process
    void provideInput(const QString& input);  // Send input to Cline's stdin

    // State queries
    QList<ClineProject> queue() const;             // All projects in queue
    ClineProject currentProject() const;           // Currently running project
    bool isBusy() const;                           // Is Cline currently working
    int queueSize() const;                         // Number of queued (not started) projects

    // Configuration
    void setClineCommand(const QString& cmd);
    void setProjectsDir(const QString& dir);
    void setInputPatterns(const QStringList& patterns);

    // Serialization
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& json);

signals:
    void projectQueued(const ClineProject& project);
    void projectStarted(const ClineProject& project);
    void projectCompleted(const ClineProject& project);
    void projectFailed(const ClineProject& project, const QString& error);
    void projectCancelled(const ClineProject& project);
    void inputNeeded(const ClineProject& project, const QString& prompt);
    void inputProvided(const ClineProject& project, const QString& response);
    void queueChanged(const QList<ClineProject>& queue);
    void outputReceived(const QString& output);   // Route to Cline terminal
    void progressUpdate(const QString& projectId, const QString& status);

private slots:
    void onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void onProcessError(QProcess::ProcessError error);
    void onReadyReadStandardOutput();
    void onReadyReadStandardError();

private:
    void startProject(ClineProject& project);
    void detectInputNeeded(const QString& outputLine);
    void persistQueue();  // Save queue to config for crash recovery

    QQueue<ClineProject> m_queue;
    ClineProject m_currentProject;
    QProcess* m_process;
    QString m_clineCommand;
    QString m_projectsDir;
    QStringList m_inputPatterns;
    bool m_busy;
};
```

**Execution flow**:
1. User (or network device) submits a project via `enqueueProject()`
2. If Cline is not busy, `startNext()` is called automatically
3. `startProject()` creates the project directory (if needed), spawns `cline` with the project description as an argument
4. stdout/stderr are captured line-by-line and emitted via `outputReceived()`
5. Each line is checked against `m_inputPatterns` (configurable regexes). Default patterns:
   - `"(?i)(y/n|yes/no|proceed\\?|continue\\?|enter.*:)"`
   - `"(?i)(waiting for|please provide|select.*option)"`
6. When a pattern matches, `inputNeeded` signal fires with the matched line as the prompt
7. The UI shows an input dialog; user types response; `provideInput()` writes to `m_process->write()`
8. On process finish, if exit code 0 → `projectCompleted`, else → `projectFailed`
9. After completion/failure, `startNext()` is called to process the queue

**Queue persistence**: The queue is serialized to `config.json` on every change so that a crash doesn't lose queued projects. On startup, persisted queue items are restored.

---

### Task 5.3: Create ClineWidget UI

**New files**: `clinewidget.h`, `clinewidget.cpp`

**Layout**:
```
+--------------------------------------------------+
| Cline Queue                      [Submit Project]   |
+--------------------------------------------------+
| CURRENT PROJECT (if running)                        |
| ┌──────────────────────────────────────────────┐   |
| │ ▶ auth-refactor (Running)                     │   |
| │ "Refactor auth to use JWT tokens"             │   |
| │ Started: 2 min ago | From: laptop             │   |
| │ ┌──────────────────────────────────────────┐  │   |
| │ │ [Cline output log...]                    │  │   |
| │ └──────────────────────────────────────────┘  │   |
| └──────────────────────────────────────────────┘   |
+--------------------------------------------------+
| ⚠ INPUT NEEDED (shown only when Cline asks)        |
| "Do you want to create a new database? (y/n)"      |
| [__response input______________] [Send]             |
+--------------------------------------------------+
| QUEUE (QListWidget, drag-reorderable)               |
| ┌──────────────────────────────────────────────┐   |
| │ 1. api-endpoint    Queued   from: local       │   |
| │ 2. frontend-fix    Queued   from: workstation │   |
| │ 3. test-suite      Queued   from: laptop      │   |
| └──────────────────────────────────────────────┘   |
+--------------------------------------------------+
| COMPLETED                                           |
| ┌──────────────────────────────────────────────┐   |
| │ ✓ logging-update   Done    2h ago             │   |
| │ ✗ db-migration     Failed  4h ago             │   |
| └──────────────────────────────────────────────┘   |
+--------------------------------------------------+
```

**"Submit Project" dialog**: Opens a form with:
- Project name (text input)
- Description (multiline text area — this is what Cline receives as instructions)
- Target directory (text input with browse button, defaults to `projectsDir/projectName`)
- Submit button

**Queue list features**:
- Drag-and-drop reordering (QListWidget with `setDragDropMode`)
- Right-click context menu: Cancel, Remove, Move to Top
- Each item shows: name, status badge, source device name

**Input needed section**:
- Only visible when `ClineProject.needsManualInput == true`
- Highlighted with warning color (yellow/amber border)
- Text input + Send button
- Auto-focuses when it appears

---

### Task 5.4: Add to CMakeLists.txt and MainWindow

Add files to CMakeLists, integrate into MainWindow with a "Cline Queue" tab.
Connect `ClineManager::outputReceived` to `m_multiTerminal->clineTerminal()->appendOutput()`.
Connect `ClineManager::inputNeeded` to toast notification + tab switch to Cline Queue.

**Verification**: Submit a project, confirm it appears in the queue. If Cline is installed, confirm it starts and output appears in the Cline terminal. Submit a second project while the first is running, confirm it queues. When the first completes, confirm the second starts automatically.

---

## 8. Phase 6: Live Activity Tab

**Goal**: Provide a centralized, real-time view of all events across the application — server events, Cline progress, GitHub operations, device connections, and project submissions from network devices.

---

### Task 6.1: Create ActivityManager Class

**New files**: `activitymanager.h`, `activitymanager.cpp`

**Purpose**: Central event bus that aggregates events from all subsystems and maintains an event log.

```cpp
struct ActivityEvent {
    QString id;                // UUID
    QDateTime timestamp;
    QString source;            // "server", "cline", "github", "device", "system"
    QString type;              // "info", "success", "warning", "error"
    QString title;             // Short title, e.g., "Server Started"
    QString message;           // Detail message
    QString deviceId;          // Source device (empty = local)
    QString deviceName;        // Human-readable device name
    QJsonObject metadata;      // Additional context (e.g., repo path, project name)
};

class ActivityManager : public QObject {
    Q_OBJECT
public:
    explicit ActivityManager(QObject *parent = nullptr);

    void logEvent(const ActivityEvent& event);

    // Convenience methods
    void logInfo(const QString& source, const QString& title, const QString& message);
    void logSuccess(const QString& source, const QString& title, const QString& message);
    void logWarning(const QString& source, const QString& title, const QString& message);
    void logError(const QString& source, const QString& title, const QString& message);

    // Query
    QList<ActivityEvent> recentEvents(int count = 100) const;
    QList<ActivityEvent> eventsBySource(const QString& source) const;
    int totalEventCount() const;

signals:
    void newEvent(const ActivityEvent& event);
    void eventsCleared();

public slots:
    void clear();

private:
    QList<ActivityEvent> m_events;
    int m_maxEvents;  // Ring buffer size, default 1000
};
```

---

### Task 6.2: Create ActivityWidget UI

**New files**: `activitywidget.h`, `activitywidget.cpp`

**Layout**:
```
+--------------------------------------------------+
| Live Activity                        [Clear] [⚙]   |
+--------------------------------------------------+
| Filters: [✓]Server [✓]Cline [✓]GitHub [✓]Devices  |
+--------------------------------------------------+
| ACTIVITY FEED (QListView with custom delegate)      |
| ┌──────────────────────────────────────────────┐   |
| │ 14:32:01  ● Server   Server started           │   |
| │                      Model: Qwen3.5-35B        │   |
| │ 14:31:45  ● Device   laptop connected          │   |
| │                      IP: 192.168.1.5            │   |
| │ 14:30:12  ● Cline    Project "api" completed   │   |
| │                      Duration: 12m              │   |
| │ 14:28:00  ⚠ Cline    Input needed              │   |
| │                      "Create database? (y/n)"   │   |
| │ 14:25:33  ● GitHub   Pulled my-project         │   |
| │                      3 commits fetched          │   |
| └──────────────────────────────────────────────┘   |
+--------------------------------------------------+
| Submit Project from Network                         |
| (Form shown when device submits remotely)           |
+--------------------------------------------------+
```

**Custom delegate**: Each event row shows:
- Timestamp (left, muted color)
- Source icon (colored dot matching source)
- Title (bold)
- Message (second line, muted)

**Filter checkboxes**: Toggle visibility of events by source. Filters are applied in real-time.

**Auto-scroll**: New events appear at the top. If the user has scrolled down, auto-scroll pauses until they scroll back to top.

---

### Task 6.3: Wire ActivityManager to All Subsystems

**File**: `mainwindow.cpp`, in `setupConnections()`

Connect the following signals to ActivityManager logging methods:

| Source | Signal | Activity Event |
|--------|--------|---------------|
| ServerManager | `serverStarted()` | Info: "Server Started" |
| ServerManager | `serverStopped()` | Info: "Server Stopped" |
| ServerManager | `serverError(msg)` | Error: "Server Error" with message |
| ClineManager | `projectStarted(proj)` | Info: "Project Started" with name |
| ClineManager | `projectCompleted(proj)` | Success: "Project Completed" with name |
| ClineManager | `projectFailed(proj, err)` | Error: "Project Failed" with error |
| ClineManager | `inputNeeded(proj, prompt)` | Warning: "Input Needed" with prompt |
| ClineManager | `projectQueued(proj)` | Info: "Project Queued" with name |
| GitHubManager | `cloneComplete(path)` | Success: "Repository Cloned" |
| GitHubManager | `pullComplete(path)` | Info: "Repository Pulled" |
| GitHubManager | `pushComplete(path)` | Info: "Repository Pushed" |
| GitHubManager | `cloneError/pullError/pushError` | Error: with message |
| DeviceManager | `deviceConnected(dev)` | Info: "Device Connected" with name |
| DeviceManager | `deviceDisconnected(id)` | Info: "Device Disconnected" |
| DeviceManager | `allocationChanged(id, alloc)` | Info: "Device Allocated/Deallocated" |

**Verification**: Perform various actions (start/stop server, submit project, pull repo). Confirm each action creates an event in the activity feed with correct source, type, and message.

---

## 9. Phase 7: Discord Webhook Integration

**Goal**: Send rich notifications to a Discord channel via webhook for key events: project completions, errors, queue changes, input needed, and server status changes.

---

### Task 7.1: Create DiscordWebhook Class

**New files**: `discordwebhook.h`, `discordwebhook.cpp`

**Purpose**: Sends Discord webhook messages using QNetworkAccessManager HTTP POST.

```cpp
class DiscordWebhook : public QObject {
    Q_OBJECT
public:
    explicit DiscordWebhook(QObject *parent = nullptr);
    ~DiscordWebhook();

    // Configuration
    void setWebhookUrl(const QString& url);
    void setEnabled(bool enabled);
    bool isEnabled() const;
    bool isConfigured() const;  // Has a URL set

    // Notification toggles
    void setNotifyOnComplete(bool enabled);
    void setNotifyOnError(bool enabled);
    void setNotifyOnQueueChange(bool enabled);
    void setNotifyOnInputNeeded(bool enabled);
    void setNotifyOnServerStatus(bool enabled);

    // Send methods
    void notifyProjectComplete(const ClineProject& project);
    void notifyProjectFailed(const ClineProject& project, const QString& error);
    void notifyInputNeeded(const ClineProject& project, const QString& prompt);
    void notifyQueueChange(int queueSize, const QString& currentProject);
    void notifyServerStarted(const QString& model, const QString& preset);
    void notifyServerStopped();
    void notifyError(const QString& context, const QString& error);
    void notifyCustom(const QString& title, const QString& message, int color);

    // Serialization
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& json);

signals:
    void messageSent(const QString& title);
    void messageError(const QString& error);

private:
    void sendEmbed(const QString& title, const QString& description,
                   int color, const QJsonArray& fields = {});
    void sendPayload(const QJsonObject& payload);

    QNetworkAccessManager* m_networkManager;
    QString m_webhookUrl;
    bool m_enabled;
    bool m_notifyOnComplete;
    bool m_notifyOnError;
    bool m_notifyOnQueueChange;
    bool m_notifyOnInputNeeded;
    bool m_notifyOnServerStatus;
};
```

**Discord embed format**:
```json
{
    "embeds": [{
        "title": "Project Completed",
        "description": "auth-refactor finished successfully",
        "color": 5763719,
        "fields": [
            {"name": "Duration", "value": "12 minutes", "inline": true},
            {"name": "Source", "value": "laptop", "inline": true}
        ],
        "timestamp": "2026-03-17T14:30:00.000Z",
        "footer": {"text": "Remotey"}
    }]
}
```

**Color codes**: Success = 5763719 (green), Error = 15548997 (red), Warning = 16776960 (yellow), Info = 3447003 (blue).

---

### Task 7.2: Add Discord Config to Settings

**File**: `config.h`
```cpp
struct DiscordConfig {
    QString webhookUrl;
    bool enabled;
    bool notifyOnComplete;
    bool notifyOnError;
    bool notifyOnQueueChange;
    bool notifyOnInputNeeded;
    bool notifyOnServerStatus;
};
```

**File**: `mainwindow.cpp`
**Action**: Add a "Notifications" group box to the Integrations tab (or a new Settings tab) with:
- Webhook URL text input (QLineEdit, password echo mode)
- "Test Webhook" button (sends a test embed)
- Checkboxes for each notification type
- Enable/disable toggle

---

### Task 7.3: Wire Discord to ClineManager and ServerManager

**File**: `mainwindow.cpp`, in `setupConnections()`

Connect:
- `ClineManager::projectCompleted` → `DiscordWebhook::notifyProjectComplete` (if toggle on)
- `ClineManager::projectFailed` → `DiscordWebhook::notifyProjectFailed`
- `ClineManager::inputNeeded` → `DiscordWebhook::notifyInputNeeded`
- `ClineManager::queueChanged` → `DiscordWebhook::notifyQueueChange`
- `ServerManager::serverStarted` → `DiscordWebhook::notifyServerStarted`
- `ServerManager::serverStopped` → `DiscordWebhook::notifyServerStopped`

**Verification**: Set up a Discord webhook URL, enable notifications, start the server, confirm a "Server Started" embed appears in the Discord channel.

---

## 10. Phase 8: Enhanced Model Selection

**Goal**: Expand model discovery beyond local directory scanning to include LM Studio import, HuggingFace search, direct URL downloads, and link extraction from social media posts.

---

### Task 8.1: Create ModelBrowser Class

**New files**: `modelbrowser.h`, `modelbrowser.cpp`

**Purpose**: A comprehensive model discovery and download widget that replaces the existing simple Models tab.

```cpp
class ModelBrowser : public QWidget {
    Q_OBJECT
public:
    explicit ModelBrowser(QWidget *parent = nullptr);
    ~ModelBrowser();

    // Local scanning (delegates to existing ModelManager)
    void scanLocalModels(const QString& dir);

    // LM Studio import
    void scanLmStudioModels();
    QList<ModelInfo> lmStudioModels() const;
    void importFromLmStudio(const QString& modelPath, bool symlink = true);

    // HuggingFace search
    void searchHuggingFace(const QString& query);
    void downloadFromHuggingFace(const QString& repoId, const QString& filename);

    // Direct URL download
    void downloadFromUrl(const QUrl& url, const QString& targetDir);

    // URL extraction
    static QUrl extractModelUrl(const QString& text);

    // Download management
    void cancelDownload(const QString& id);
    void pauseDownload(const QString& id);
    void resumeDownload(const QString& id);

signals:
    void localModelsScanned(const QList<ModelInfo>& models);
    void lmStudioModelsFound(const QList<ModelInfo>& models);
    void searchResults(const QList<HuggingFaceModel>& results);
    void downloadStarted(const QString& name);
    void downloadProgress(const QString& name, qint64 received, qint64 total);
    void downloadComplete(const QString& filePath);
    void downloadError(const QString& name, const QString& error);

private:
    // ... implementation details
};
```

---

### Task 8.2: Implement LM Studio Import

**In**: `modelbrowser.cpp`

**How it works**:
1. LM Studio stores downloaded models at `~/.cache/lm-studio/models/` (Linux)
2. Scan that directory recursively for `*.gguf` files
3. Present each found model with its name, size, and quantization (using existing `ModelManager::extractQuantization()`)
4. User can "import" a model by either:
   - **Symlink** (default): Create a symlink in the Remotey models directory pointing to the LM Studio model. Fast, no disk usage.
   - **Copy**: Copy the file to the Remotey models directory. Uses disk space but independent of LM Studio.
5. After import, the model appears in the local models list and can be selected for the server.

---

### Task 8.3: Implement HuggingFace Search

**In**: `modelbrowser.cpp`

**HuggingFace API** (no authentication required for public models):
- Search endpoint: `GET https://huggingface.co/api/models?search=<query>&filter=gguf&sort=downloads&direction=-1&limit=20`
- Response is a JSON array of model objects
- Each model has: `modelId`, `author`, `downloads`, `likes`, `tags`, `siblings` (file list)

**New data structure**:
```cpp
struct HuggingFaceModel {
    QString modelId;          // e.g., "TheBloke/Llama-2-7B-GGUF"
    QString author;
    QString description;
    int downloads;
    int likes;
    QStringList tags;
    QList<HuggingFaceFile> files;
};

struct HuggingFaceFile {
    QString filename;         // e.g., "llama-2-7b.Q4_K_M.gguf"
    qint64 size;              // File size in bytes
    QString quantization;     // Extracted from filename
    QUrl downloadUrl;         // Direct download URL
};
```

**Search flow**:
1. User types a query (e.g., "qwen 7b gguf") in the search box
2. `QNetworkAccessManager` sends GET request to HuggingFace API
3. Parse JSON response into `HuggingFaceModel` list
4. For each model, fetch the file list: `GET https://huggingface.co/api/models/<modelId>` (has `siblings` array)
5. Filter `siblings` to only show `.gguf` files
6. Display results in a table/list showing: model name, author, downloads, available quantizations

**Rate limiting**: Cache search results for 5 minutes. Show a "searching..." indicator during API calls. Handle HTTP 429 (rate limited) gracefully with a toast notification.

---

### Task 8.4: Implement Download System

**In**: `modelbrowser.cpp`

**Download features**:
- **Progress tracking**: Use `QNetworkReply::downloadProgress` signal to track bytes received vs total
- **Resume support**: Use HTTP `Range` header for resuming interrupted downloads. Check for partial file on disk, send `Range: bytes=<size>-` header
- **Disk space check**: Before starting a download, check available disk space with `QStorageInfo` and warn if insufficient
- **Concurrent downloads**: Allow up to 2 simultaneous downloads (configurable)
- **Download queue**: Additional downloads are queued
- **Cancel/pause**: User can cancel or pause active downloads

**Download UI** (within ModelBrowser widget):
```
+--------------------------------------------------+
| Downloads                                           |
| ┌──────────────────────────────────────────────┐   |
| │ llama-2-7b.Q4_K_M.gguf                       │   |
| │ ████████████████░░░░ 67% (2.3/3.4 GB) [Cancel]│  |
| │                                               │   |
| │ qwen-14b.Q5_K_S.gguf                          │   |
| │ ██░░░░░░░░░░░░░░░░░ 12% (1.1/8.9 GB) [Cancel]│  |
| └──────────────────────────────────────────────┘   |
+--------------------------------------------------+
```

---

### Task 8.5: Implement URL Extraction (Twitter/X, Direct Links)

**In**: `modelbrowser.cpp`

**`extractModelUrl()` static method**:
1. Input: any text (could be a URL, a tweet, a message)
2. Extract all URLs from the text using regex: `https?://[^\s<>"]+`
3. For each URL, determine its type:
   - **Direct .gguf link**: URL ends with `.gguf` → use directly
   - **HuggingFace model page**: URL matches `huggingface.co/<author>/<model>` → fetch the API endpoint to get file list
   - **HuggingFace file link**: URL matches `huggingface.co/<author>/<model>/resolve/main/<file>.gguf` → use directly
   - **Twitter/X link**: URL matches `twitter.com/*/status/*` or `x.com/*/status/*` → fetch the page, extract any HuggingFace or direct model links from the page content (using QNetworkAccessManager GET, parse the response text for model URLs)
   - **Unknown**: Return empty URL

**UI**: A "Paste URL" text input at the top of the Models tab. User pastes any link, the system detects the type and either starts a download or shows search results.

---

### Task 8.6: Rebuild Models Tab with ModelBrowser

**File**: `mainwindow.cpp`
**Changes**: Replace the existing `createModelsTab()` with a tab containing the `ModelBrowser` widget.

**New Models tab layout**:
```
+--------------------------------------------------+
| Models                                              |
+--------------------------------------------------+
| Paste URL: [_____________________________] [Fetch]  |
+--------------------------------------------------+
| [Local] [LM Studio] [HuggingFace] [Downloads]      |  ← sub-tabs
+--------------------------------------------------+
| (content depends on selected sub-tab)               |
+--------------------------------------------------+
```

**Sub-tabs**:
- **Local**: Existing model list (from ModelManager scan)
- **LM Studio**: Models found in LM Studio directory
- **HuggingFace**: Search box + results list
- **Downloads**: Active and completed downloads

**Verification**: Search for "qwen gguf" in HuggingFace tab, confirm results appear. Start a download, confirm progress bar updates. Import an LM Studio model via symlink, confirm it appears in Local tab.

---

## 11. Phase 9: MainWindow Restructuring

**Goal**: Replace the QTabWidget with a VS Code-style sidebar navigation to handle the expanded feature set without tab overcrowding. This is the final integration phase that ties everything together.

---

### Task 9.1: Replace QTabWidget with Sidebar + QStackedWidget

**File**: `mainwindow.cpp`, `setupUI()`

**Current**: Single `QTabWidget` with 5 tabs.
**New**: Left sidebar with icon buttons + `QStackedWidget` for content panels.

**Sidebar layout** (vertical, 60px wide, dark background):
```
┌────┐
│ ⚙  │  Configuration
│ 📦 │  Models
│ 💻 │  Devices
│ 🔗 │  GitHub
│ 🤖 │  Cline Queue
│ 📊 │  Activity
│ 📱 │  Terminal
│ 🔌 │  Settings
└────┘
```

**Implementation**:
- `QFrame* m_sidebar` (vertical layout, fixed width 60px)
- 8 `QPushButton` instances (icon-only, 48x48, checkable for active state)
- `QStackedWidget* m_contentStack` (takes the remaining space)
- Clicking a sidebar button switches the stacked widget index
- Active button gets highlighted background color (accent color from Theme)
- Tooltip on hover shows the section name

---

### Task 9.2: Create Settings Panel

**Purpose**: Consolidate Integrations + Discord webhook + general app settings into one panel.

**Sections**:
1. **Integration Configs** (moved from old Integrations tab) — Cline, Continue, Cursor, Aider, Open WebUI config generators
2. **Discord Notifications** — Webhook URL, enable/disable, notification type toggles
3. **General** — Theme selector, model scan directory, Cline command path
4. **About** — App version, links

---

### Task 9.3: Update CommandPalette Commands

**File**: `commandpalette.cpp`, `populateCommands()`
**Changes**: Update command list to reflect new navigation:
- Remove "benchmark" command
- Add: "devices", "github", "cline", "activity"
- Update tab index references to use the new `m_contentStack` indices
- Add action commands: "Submit Project", "Clone Repository", "Start Discovery"

---

### Task 9.4: Update All Tab Index References

**File**: `mainwindow.cpp`
**Action**: Replace all `m_tabWidget->setCurrentIndex(N)` calls with `m_contentStack->setCurrentIndex(N)` using the new indices:
- 0 = Configuration
- 1 = Models
- 2 = Devices
- 3 = GitHub
- 4 = Cline Queue
- 5 = Activity
- 6 = Terminal
- 7 = Settings

---

### Task 9.5: Wire All New Components Together

**File**: `mainwindow.cpp`, constructor and `setupConnections()`

**Final wiring checklist**:
1. ActivityManager receives events from: ServerManager, ClineManager, GitHubManager, DeviceManager
2. DiscordWebhook receives events from: ClineManager, ServerManager
3. MultiTerminal receives output from: ServerManager (→server tab), GitHubManager (→github tab), ClineManager (→cline tab), DeviceManager (→network tab)
4. DeviceManager receives API key from Config
5. ClineManager receives project submissions from DeviceManager (via WebSocket messages)
6. PresetManager updates ServerManager's startup parameters
7. ModelBrowser integrates with existing ModelManager for local scanning

---

## 12. Complete File Manifest

### New Files (24 files)

| File | Phase | Purpose |
|------|-------|---------|
| `multiterminal.h` | 1 | Multi-tab terminal container |
| `multiterminal.cpp` | 1 | Multi-tab terminal implementation |
| `presetmanager.h` | 2 | Server preset management |
| `presetmanager.cpp` | 2 | Server preset implementation |
| `devicemanager.h` | 3 | Network device discovery/communication |
| `devicemanager.cpp` | 3 | UDP broadcast, WebSocket server |
| `devicewidget.h` | 3 | Device allocation UI |
| `devicewidget.cpp` | 3 | Device list, status, controls |
| `githubmanager.h` | 4 | Git CLI operations |
| `githubmanager.cpp` | 4 | Clone, pull, push, status via QProcess |
| `githubwidget.h` | 4 | GitHub integration UI |
| `githubwidget.cpp` | 4 | Repo list, clone form, status display |
| `clinemanager.h` | 5 | Cline process queue management |
| `clinemanager.cpp` | 5 | Queue, execution, input detection |
| `clinewidget.h` | 5 | Cline queue UI |
| `clinewidget.cpp` | 5 | Queue display, input prompt, submission |
| `activitymanager.h` | 6 | Central event bus |
| `activitymanager.cpp` | 6 | Event aggregation, logging |
| `activitywidget.h` | 6 | Live activity feed UI |
| `activitywidget.cpp` | 6 | Event list, filters, auto-scroll |
| `discordwebhook.h` | 7 | Discord webhook notifications |
| `discordwebhook.cpp` | 7 | HTTP POST to Discord API |
| `modelbrowser.h` | 8 | Enhanced model discovery/download |
| `modelbrowser.cpp` | 8 | HF search, LM Studio import, downloads |

### Deleted Files (2 files)

| File | Phase | Reason |
|------|-------|--------|
| `benchmarkwidget.h` | 1 | Feature removed |
| `benchmarkwidget.cpp` | 1 | Feature removed |

### Modified Files (7 files)

| File | Phases | Key Changes |
|------|--------|-------------|
| `CMakeLists.txt` | 1-8 | Add Qt6::WebSockets, all new sources, remove benchmark |
| `mainwindow.h` | 0-9 | New members for all managers/widgets, sidebar nav |
| `mainwindow.cpp` | 0-9 | Bug fixes, new tabs/panels, sidebar, all wiring |
| `servermanager.h/cpp` | 0, 2 | Bug fixes, preset-based startup |
| `config.h/cpp` | 0, 2-8 | Bug fix, new data structs, extended JSON schema |
| `gpuinfo.cpp` | 0 | Bug fixes (re-entrant guard, AMD regex, Intel PCI) |
| `modelmanager.h/cpp` | 0 | Bug fix (rename conflicting slots) |
| `commandpalette.cpp` | 1, 9 | Remove benchmark cmd, add new nav commands |

---

## 13. Final CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.16)
project(llama-desktop VERSION 3.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network WebSockets)

set(SOURCES
    main.cpp
    mainwindow.cpp
    config.cpp
    theme.cpp
    servermanager.cpp
    gpuinfo.cpp
    terminal.cpp
    modelmanager.cpp
    commandpalette.cpp
    toastnotification.cpp
    multiterminal.cpp
    presetmanager.cpp
    devicemanager.cpp
    devicewidget.cpp
    githubmanager.cpp
    githubwidget.cpp
    clinemanager.cpp
    clinewidget.cpp
    activitymanager.cpp
    activitywidget.cpp
    discordwebhook.cpp
    modelbrowser.cpp
)

set(HEADERS
    mainwindow.h
    config.h
    theme.h
    servermanager.h
    gpuinfo.h
    terminal.h
    modelmanager.h
    commandpalette.h
    toastnotification.h
    multiterminal.h
    presetmanager.h
    devicemanager.h
    devicewidget.h
    githubmanager.h
    githubwidget.h
    clinemanager.h
    clinewidget.h
    activitymanager.h
    activitywidget.h
    discordwebhook.h
    modelbrowser.h
)

add_executable(llama-desktop ${SOURCES} ${HEADERS})

target_link_libraries(llama-desktop PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Network
    Qt6::WebSockets
)
```

---

## 14. Verification Plan

| Phase | Test | How to Verify |
|-------|------|--------------|
| 0 | Bug fixes | Start/stop server: single toast, correct button states. GPU info refreshes. AMD/Intel detected. API key encrypted in config.json. |
| 1 | Multi-terminal | Server logs appear in "Server" tab. Other tabs exist and accept output. Benchmark tab and code fully removed. |
| 2 | Presets | Select each preset, start server, verify binding with `ss -tlnp`. Confirm auth requirements match preset. |
| 3 | Devices | Start discovery, verify UDP broadcast with `tcpdump`. Connect WebSocket client from another machine. Verify device appears in UI. Toggle allocation. |
| 4 | GitHub | Add a local repo, verify status/branch/commit info. Clone a public repo, verify progress in terminal. Pull and confirm output. |
| 5 | Cline Queue | Submit two projects. First starts, second queues. First completes, second auto-starts. Test input detection with a mock script that prompts. |
| 6 | Activity | Perform actions from each subsystem. Verify events appear in feed with correct source/type. Test filters. |
| 7 | Discord | Configure webhook, send test message. Start server, verify Discord notification. Complete a project, verify notification. |
| 8 | Models | Search HuggingFace for "llama gguf". Start a download. Import from LM Studio path. Paste a HuggingFace URL, verify model detected. |
| 9 | Sidebar | All 8 sections accessible via sidebar. Active section highlighted. Command palette commands work with new indices. |
| Build | Compilation | `cmake .. && make -j$(nproc)` succeeds with zero errors and zero warnings. |
