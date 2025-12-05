# ===============================
# zsh-get-man plugin loader
# ===============================

plugin_dir="${0:A:h}"

: "${ZSH_GET_MAN_PAGER:=less}" #  Default pager
: "${ZSH_GET_MAN_BINDKEY:="^H"}" # Default bindkey: Ctrl-H
: "${ZSH_GET_MAN_PAGER_OFFSET:="0"}" # Default pager offset 

if [[ ! -x "$plugin_dir/bin/zsh_man" ]]; then
    print "[zsh-get-man] Compiling zsh_man..."
    make -C "$plugin_dir" || {
        print "[zsh-get-man] ERROR: compilation failed"
        return 1
    }
fi

source "$plugin_dir/functions/zsh_get_man.zsh"

zle -N zsh_get_man
bindkey "$ZSH_GET_MAN_BINDKEY" zsh_get_man
