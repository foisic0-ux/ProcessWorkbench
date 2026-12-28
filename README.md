# Process Workbench

Process Workbench is a native Windows x64 application for system monitoring, process management, executable inspection, network diagnostics, and minidump analysis.

Built with C++20, Win32 API, Windows Common Controls, DbgHelp, and CMake.

## Features

### System Process Monitor

Monitor running Windows processes through a native desktop interface.

The process table displays

- Process name
- Process ID (PID)
- Parent process ID (PPID)
- CPU usage
- Working set memory
- Private memory usage
- Thread count
- Handle count
- Process architecture
- Process category
- Executable path
- Read and write I/O rates
- Digital signature status

Process information automatically refreshes every two seconds.

The interface supports filtering, column sorting, and adjustable panels.

### Digital Signature Verification

Executable signatures are checked automatically in the background.

Supported statuses

- **Signed** — Windows successfully verified the signature under the local trust policy.
- **Not signed** — the verification mechanism did not find a signature.
- **Verification error** — signature verification failed.
- **Unavailable** — the executable path could not be obtained.
- **Checking** — verification is in progress.

Results are cached for five minutes.

Verification uses the Windows trust mechanism without online certificate revocation checks.

### Process Management

Right-click a process to access management actions.

Available operations include

- Force terminate a process
- Terminate a process tree
- Suspend a process
- Resume a process
- Change process priority
- Request application window closure
- Navigate to the parent process
- Open the executable's folder
- View file properties
- Copy the process ID
- Copy the executable path
- Verify the digital signature
- Create a diagnostic minidump

The application includes a read-only mode that disables management operations.

Some operations require administrator privileges.

### Network Monitor

A dedicated network tab displays TCP and UDP endpoints.

Supported protocols

- TCP/IPv4
- TCP/IPv6
- UDP/IPv4
- UDP/IPv6

The network table includes

- Protocol
- PID
- Process name
- Local IP address and port
- Remote IP address and port
- TCP connection state
- First observed time
- Last observed time
- Executable path

Network snapshots refresh every second while the network tab is active and automatic updates are enabled.

Additional capabilities

- Pause and resume monitoring
- Filter by PID, address, port, or executable path
- Sort network entries
- Export visible entries to CSV
- Copy connection information
- Navigate to the associated process
- Retain disappeared entries for approximately 15 seconds

Connections that start and end between snapshots may not be detected.

### Module Inspector

Inspect DLL and EXE modules loaded into a selected process.

Module information includes

- Module name
- Base address
- Image size
- Full file path

Available actions include

- Open PE analysis
- Copy module information
- View file properties
- Verify file signatures
- Find applications using the selected file

File usage detection relies on Windows Restart Manager and may not identify every application using a file.

### Thread Inspector

View available information about process threads.

The thread table includes

- Thread ID
- Thread priority
- Accumulated CPU time
- Start address

Data availability depends on Windows permissions and process state.

### PE Analyzer

Inspect Windows executable files and DLLs without executing their code.

Supported formats

- PE32
- PE32+

Analysis includes

- File size
- Machine architecture
- Image base
- Entry point RVA
- Section names
- Section virtual addresses
- Raw file offsets
- Section sizes
- Section characteristics
- Section entropy
- Imported libraries
- Imported functions
- Named exports
- ASCII strings
- UTF-16LE strings

The string scanner examines the first 32 MiB of the file.

Entropy analysis uses a combined sample limit of 64 MiB.

Reports can be copied or saved as UTF-8 text files.

### PE File Comparison

Compare two executable files or DLLs.

The comparison report includes

- SHA-256 hashes
- File sizes
- Machine architecture
- Image base
- Entry point RVA
- PE timestamps
- Added sections
- Removed sections
- Changed section contents
- Changed section metadata
- Added imports
- Removed imports
- Added named exports
- Removed named exports
- Number of differing bytes
- First offsets of differing byte ranges

Byte comparison is performed using file offsets.

Moving data between sections or changing file layout may increase the number of reported differences.

### Minidump Generator

Create diagnostic Windows minidumps for accessible processes.

Two modes are available.

#### Basic Minidump

Includes available process, module, thread, and stack information.

#### Extended Minidump

Adds handle information and virtual memory region metadata.

Dump generation runs in a separate helper process.

The application supports cancellation of an ongoing dump operation.

Full process memory is not collected by these modes.

Minidumps may contain sensitive information. Store them securely.

### Minidump Analyzer

Open existing Windows minidump files for inspection.

Available information depends on the streams present in the dump.

The analyzer can display

- Processor architecture
- Process ID
- Process timing information
- Loaded modules
- Unloaded modules
- Module base addresses
- Thread information
- Available x64 instruction pointer values
- Module-relative addresses
- Accumulated thread CPU time
- Exception code and address
- Handle type summaries
- Virtual memory region summaries
- Captured memory range sizes

Reports can be copied or saved as UTF-8 TXT files.

The analyzer does not provide full symbolic stack unwinding.

### Minidump Comparison

Compare the module lists of two minidumps.

The report identifies

- Added modules
- Removed modules
- Changed base addresses
- Changed image sizes
- Changed timestamps

Base address differences may be caused by Address Space Layout Randomization (ASLR).

### Handle Inspector

The Handles tab displays accessible handle information for the selected process.

Available fields

- Handle value
- Object type
- Granted access mask
- Handle attributes

Handle snapshots refresh approximately every ten seconds during active inspection.

The interface supports filtering and disabling handle inspection for individual processes.

Closing a selected handle requires confirmation and is restricted to eligible user-owned processes in the current session.

Closing a handle can disrupt the owning application. A closed handle cannot be restored by the monitor.

### Performance History

The History tab displays graphs for the selected process.

Available metrics

- CPU usage
- Working set memory
- Private memory
- Read I/O rate
- Write I/O rate

History is retained for up to 120 seconds and 120 samples per process.

### Process Activity Log

The application records observed process starts and exits.

The activity log retains up to 100 events.

Processes that start and terminate between snapshots may not appear in the log.

### Data Export

Supported export formats

| Format | Usage |
|--------|-------|
| CSV | Process tables |
| CSV | Network endpoints |
| JSON | Selected process analysis |
| TXT | PE analysis reports |
| TXT | PE comparison reports |
| TXT | Minidump analysis reports |
| TXT | Minidump comparison reports |

Text reports use UTF-8 encoding.

## Included Files

| File | Description |
|------|-------------|
| `ProcessWorkbench.exe` | Main Windows x64 application |
| `ExamplePlugin.dll` | Example plugin for the plugin host |
| `plugin_api.h` | C++ header defining the plugin interface |

## Installation

1. Download `ProcessWorkbench.exe`.
2. Place it in a directory of your choice.
3. Optionally download `ExamplePlugin.dll` for plugin testing.
4. Run `ProcessWorkbench.exe`.

No installer is required.

Administrator privileges may be necessary for certain Windows processes and operations.

## Plugin System

Process Workbench supports trusted DLL plugins running in a separate host process.

The plugin interface is defined in `plugin_api.h`.

The example DLL demonstrates the cooperative plugin protocol.

Supported operations include

- Starting a plugin
- Viewing its host process
- Requesting plugin termination
- Signaling the plugin stop event
- Unloading the DLL after its entry point returns

Plugins execute with the permissions of their host process.

Only load plugins from trusted sources.

## Localization

Process Workbench supports **English** and **Russian**.

Use the **Language / Язык** menu in the top bar to switch between languages. Changing the language restarts the application and saves the preference for the current Windows user.

Changing the language restarts the application and saves the preference for the current Windows user.

## Command-Line Analysis

The application supports command-line analysis modes.

```powershell
ProcessWorkbench.exe --analyze-pe "C:\Files\example.exe"
```

```powershell
ProcessWorkbench.exe --analyze-dump "C:\Files\process.dmp"
```

Reports are written to standard output as UTF-8 when output is redirected.

## Keyboard Shortcuts

| Shortcut | Action |
|----------|--------|
| F5 | Refresh data |
| Ctrl+F | Focus the main filter |
| Ctrl+L | Focus the details filter |

Right-click table entries to access contextual actions.

## System Requirements

- Windows 10 or Windows 11 x64
- 64-bit Windows environment
- Additional permissions for restricted process information

Windows may deny access to protected processes even when the application runs as administrator.

## Security and Limitations

Process Workbench is intended for system diagnostics, software inspection, and authorized process management.

Important considerations

- Terminating processes may cause data loss.
- Suspending processes may interrupt dependent applications.
- Closing handles may destabilize the owning application.
- Minidumps may contain passwords, tokens, and other sensitive information.
- A valid digital signature does not guarantee that a file is safe.
- Missing signatures do not establish that a file is malicious.
- Network monitoring uses periodic Windows endpoint snapshots.
- Arbitrary DLL unloading from external processes is unsupported.

The application does not bypass Windows kernel protection or disable antivirus software.

## Distribution

This repository contains the compiled application and the plugin interface files.

The complete application source code is not included in this distribution.
