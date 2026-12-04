# File Viewer

A small C application that uses GTK 4 to display files and directories in an expandable tree. It starts in the current working directory and recursively lists its contents. Symbolic links are displayed without following them.

## Build

You need a C compiler, Make, pkg-config, and the GTK 4 development headers. On Ubuntu or Debian, including under WSL, install them with:

```sh
sudo apt install build-essential pkg-config libgtk-4-dev
```

From the project directory, run:

```sh
make
```

## Run

To browse the project directory, run:

```sh
./file-viewer
```

To browse another directory, change to that directory and launch the executable by its path:

```sh
cd /path/to/directory
/path/to/file-viewer/file-viewer
```

If you see Mesa or EGL warnings when running from the project directory in WSL, try the Cairo renderer:

```sh
GSK_RENDERER=cairo ./file-viewer
```

## Demo

![File Viewer dsiplaying an expandable directory tree](docs/file_viewer_demo.gif)

## Releases

See [v0.1.0](https://github.com/kbryzgin/file-viewer/releases/tag/v0.1.0) for the first working release.
