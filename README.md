---

# 📝 zsh-get-man

[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0)

**zsh-get-man** is a minimal **Zsh plugin** that lets you instantly open the relevant section of a command’s `man` page based on the option or subcommand under your cursor.
It supports **short options** (`-v`), **long options** (`--version`), and **subcommands** (`commit`), and works with customizable pagers such as `less` or `bat`.

---

## ⚡ Features

* Jump directly to the matching section of a `man` page based on cursor position
* Full support for **short options**, **long options**, and **subcommands**
* Configurable pager (`less`, `bat`, etc.)
* Customizable bindkey
* Lightweight implementation: Zsh script + small C helper binary

---

## 🎬 Demo

![Demo](./img/demo.gif)
*Move the cursor over an option or subcommand, press the bindkey, and jump straight to the correct section of the man page.*

---

## 🛠 Requirements

* **Zsh** ≥ 5.x
* `man`
* `less` or `bat` (optional)
* Included `zsh_man` C binary

---

## 📦 Installation

Clone the repository:

```bash
git clone https://github.com/IMprojtech/zsh-get-man.git ~/.zsh/zsh-get-man
```

Load the plugin in your `~/.zshrc`:

```bash
source ~/.zsh/zsh-get-man/zsh-get-man.plugin.zsh
```

---

## ⚙️ Configuration

### **Pager**

Default pager: `less`

To use `bat`:

```bash
export ZSH_GET_MAN_PAGER="bat --paging=always"
```

### **Pager Offset**

Some pagers — such as `bat` — add header lines before displaying the content.
To compensate for these extra lines, you can manually set an offset:

```bash
export ZSH_GET_MAN_PAGER_OFFSET=3
```

Default value:

```bash
export ZSH_GET_MAN_PAGER_OFFSET=0
```

> 💡 *Use this if your pager inserts extra header lines, titles, or padding.*

---

### **Bindkey**

Default keybinding: **Ctrl+H**

To change it:

```bash
export ZSH_GET_MAN_BINDKEY="^A"
```

You can assign any preferred key combination.

---

## 🚀 Usage

1. Type a command, for example:

   ```bash
   ls -l
   ```
2. Move the cursor over the option or subcommand
3. Press the configured keybinding (default: **Ctrl+H**)
4. The corresponding `man` page section opens automatically

---

## 🔧 Building the C Binary

If the `zsh_man` binary is not compiled automatically:

```bash
cd ~/.zsh/zsh-get-man
make
```

---

## 📌 Notes

* Supports short options, long options, and subcommands
* Works with `less` and `bat`
* Line offset can be adjusted via `ZSH_GET_MAN_PAGER_OFFSET`
* Minimal, fast, portable implementation

---

## 📜 License

Released under the **GPLv3** license.

---
