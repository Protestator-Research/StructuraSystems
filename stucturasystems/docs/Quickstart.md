``` YaML
name: Quickstart
title: Structura Systems Quickstart
description: A five minute tour of the app
maintainer: Structura Systems
```

# Quickstart

This document is read-only. It is built from the same cards you use for your own models, so you can already see how they look.

## What is Structura Systems

Structura Systems is a desktop tool for SysML v2 models. A project is a document made of cards. Each card holds Markdown text, a YAML header, SysML v2 code or KerML code. You write documentation and model side by side, check the model with the built-in parser and, if you want, keep it on a SysML v2 server.

## The window

- **Navigation rail** (left): Explorer for your local projects, Online for projects on a server, Twins for digital twins. Click a destination again to hide the side panel.
- **Editor** (center): every open project is a tab. The toolbar above the cards has the buttons for splitting the editor, saving, checking (parse), committing, uploading and switching the theme. At its right end are the Settings button and the More menu, which opens this Quickstart and the About dialog.
- **Problems sheet** (bottom): lists what the parser found. Drag its edge to resize it.
- **Status bar**: shows the last message, the number of elements and whether you are connected to a server.

## Open a folder or create a project

- Press `Ctrl+O` to open a folder. Every .md, .kerml, .sysml, .xml and .json file in it appears in the Explorer. `Ctrl+Shift+O` opens single files.
- Double-click a project, or select it and press Enter, to open it in a tab. Use the filter field to narrow the list.
- Press `Ctrl+N` to create a new project. Choose Local to create a Markdown file in your working directory. Online needs a server connection.
- The working directory can be changed in the settings (`Ctrl+,`).

## Working with cards

Every block of a Markdown file becomes one card: a paragraph, a heading, a list or a code block. A fenced code block with the language sysml or kerml becomes a SysML v2 or KerML card. The card below is an example of a SysML v2 card:

``` SysMLv2
package VehicleExample {
    private import ScalarValues::*;
    part def Vehicle {
        attribute mass : Real;
    }
    part car : Vehicle {
        attribute :>> mass = 1500;
    }
}
```

- **Edit:** double-click a card, or use the pencil button that appears when you hover over it. Press `Ctrl+Enter` to apply your changes or `Esc` to cancel. Inside the editor you can change the language of the card (Markdown, YAML, SysMLv2, KerML).
- **Add:** hover between two cards and click the plus line, or open the insert button of a card and choose Insert above or Insert below. Pick the language of the new card.
- **Reorder:** use the arrow buttons of a card to move it up or down.
- **Delete:** use the trash button of a card. You are asked to confirm.
- **Split editor:** press `Ctrl+\` to show two projects next to each other. You can also right-click a tab and choose Open to the side, or drag a tab onto one side of the editor. Press `Ctrl+\` again to close the split.
- **Save:** press `Ctrl+S`. A dot in the tab title marks unsaved changes. Saving is available for local files only.

## Check your model

Press `F5` to parse the current project. The parser checks all SysML v2 and KerML cards. The Problems sheet lists the findings with line and column. Click a finding to jump to its card. Cards with problems are marked, and the status bar shows how many elements were found. If a name cannot be found, the parser also looks into the libraries you set up in the settings.

## Work online

- Open the settings (`Ctrl+,`) and enter the server address, your user name and your password. Then open the Online panel and click Connect.
- If the server uses a certificate that is not officially valid (for example a self-signed one), a dialog shows the certificate before anything is sent to the server, neither your user name nor your password. Check the fingerprint, then choose Trust certificate or Cancel. A trusted certificate is remembered for this server only; if the server later presents another one, there is no automatic login, and the dialog warns you when you click Connect. Adding a remote with an `https://` address checks the certificate the same way.
- Double-click a project in the Online panel to open it. Online projects are not saved to a file. Use the commit button in the toolbar, give a message, and your changes are stored on the server.
- The branch chip in the toolbar shows the current branch. Use it to switch branches or to create a new one. The history button opens a panel with the commits of the branch. There you can open an older commit (it is shown read-only until you return to the head of the branch) or create a branch from a commit.
- To publish a local project, open it while connected and click the upload button in the toolbar. It is created as a new online project.

## Digital twins

Open an online project, then switch to Twins in the navigation rail. The panel lists the projects that already have digital twins. Click Create digital twin, enter a name, check your input and create it. The twin is made from the current commit of the open project.

## Keyboard shortcuts

| Shortcut | Action |
| --- | --- |
| `Ctrl+O` | Open folder |
| `Ctrl+Shift+O` | Open files |
| `Ctrl+N` | New project |
| `Ctrl+S` | Save the current project (local files) |
| `F5` | Parse and check the current project |
| `Ctrl+W` | Close the current tab |
| `Ctrl+\` | Split the editor or close the split |
| `Ctrl+,` | Settings |
| `Alt+F4` (Windows), `Ctrl+Q` (Linux, macOS) | Quit |
| `Ctrl+Enter` or `Esc` | Apply or cancel editing of a card |

You can close this tab with `Ctrl+W`. Open it again any time from the More menu in the toolbar, or with the Quickstart card on the start page (shown while no document is open).
