# AMIDONE V2

![AMIDONE V2 interface on the Code Engine background](docs/preview.png)

Marbled panels surround three tabs with independent settings and a draggable preview editor.

Built with Dear ImGui and C++ for Windows. All controls operate locally on the interface and its sample data.

## Try it

1. Scroll **Combat** with the wheel. Click a binding and press a key. **Esc** or **Backspace** clears it.
2. Choose **Change color theme** for light or dark mode. Open **Primary Color** and drag the picker by its top edge.
3. In **ESP**, drag labels to any edge of the frame. Use the sliders icon to move elements between **Active** and **Disabled**.

## Build on Windows

Install **Visual Studio 2026** with **Desktop development with C++**, the x64 MSVC toolchain, and a Windows SDK. The project uses C++20 and DirectX 11.

Open [AmidoneV2.sln](AmidoneV2.sln), select **Release | x64** and press **Ctrl+F5**. The build writes to `bin/Release/AmidoneV2.exe`.

To run the optional offline check, open PowerShell 7 in the repository root.

```powershell
.\build.ps1 -Test
```

Start reading the code in [framework/helpers/pages.cpp](framework/helpers/pages.cpp).

## Source layout

- [framework/gui.cpp](framework/gui.cpp) contains the main interface implementation. [framework/main.cpp](framework/main.cpp) hosts the Win32 application.
- [Widgets](framework/widgets) and [helpers](framework/helpers) implement the controls and drawing utilities. [Headers](framework/headers) expose their interfaces.
- [Data](framework/data) holds the resources. [Settings](framework/settings) includes the Visual Studio property sheet.
- [Dear ImGui](thirdparty/imgui) ships with its [license](thirdparty/imgui/LICENSE.txt).

## Design reference and rights

The supplied *GUI MENU AMIDONE V2* recording, video ID `t1KO8sgXEsA`.

This unofficial study grants no rights to the reference, artwork or trademarks. Check the separate license terms for Dear ImGui, fonts and other dependencies before redistribution.
