# Instruction Set Simulator

Command line tool for simulating different computer architectures and instruction sets. Implements logic for stepping, running, breakpoints, watches, and more.

To compile, run `cmake -B build` and `cmake --build build`.

The tool consists of a core executable and dynamic libraries representing different architectures. It expects to be passed an architecture name and a `.asm` file contains an assembly program. For more info call `simulator --help`.

When the tool is running, it awaits user input commands. Enter `help` for a list of commands.

## Instruction Set VSCode Syntax Highlighting

In VSCode, you can display `.asm` files according to custom syntax rules.

The architecture directories (in `./architectures/*/`) may contain `.json` files for TextMate syntax rules. The `*.tmLanguage.json` file defines regex patterns for different types of tokens, e.g. instructions, labels, registers.


### Colour Rules in User Settings

In user `settings.json` (opened though CTRL + SHIFT + P), add the following setting:
```
"editor.tokenColorCustomizations": {
    "textMateRules": [
    ]
}
```

Then add display rules for the different patterns, where you can specify colours and font weights. For example, using MCV2 instruction set rules:
```
"editor.tokenColorCustomizations": {
    "textMateRules": [
        {
            "scope": "keyword.instruction.mcv2",
            "settings": {
                "foreground": "#569CD6",
                "fontStyle": "bold"
            }
        },
        {
            "scope": "keyword.control.branch.mcv2",
            "settings": {
                "foreground": "#C586C0"
            }
        },
        ...
    ]
}
```

### launch.json

In `.vscode/launch.json`, add the following to the "configurations" list, inserting the correct architecture file path (the folder containing the `package.json`):
```
{
    "name": "Launch Syntax Highlighting Extension",
    "type": "extensionHost",
    "request": "launch",
    "args": [
        "--extensionDevelopmentPath=${workspaceFolder}/architectures/INSERT_NAME_HERE"
    ]
}
```

### Running

Go to the Run and Debug menu, or press F5 with no files open. Select "Launch Syntax Highlighting Extension". This will open a new debugging window, where you can open any `.asm` files, and they will be displayed according to your highlighting rules.