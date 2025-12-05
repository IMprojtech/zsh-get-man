# ===============================
# zsh-get-man function
# ===============================

function zsh_get_man() {

    local full_line="$BUFFER"
    local cursor_pos="$CURSOR"
    
    local exe="${${(%):-%x}:A:h}/../bin/zsh_man"

    local parsed_out="$($exe "$cursor_pos" "$full_line")"

    local base_cmd opt_type opt_value <<< "$parsed_out"
    read -r base_cmd opt_type opt_value <<< "$parsed_out"

    local pager="$ZSH_GET_MAN_PAGER" 
    local offset="$ZSH_GET_MAN_PAGER_OFFSET"
    local match_rule=""

    case "$opt_type" in
        -) match_rule="^[[:space:]]*-${opt_value}([^[:space:]]*|$)" ;;
        --) match_rule="^[[:space:]]*--${opt_value}([^[:space:]]*|$)" ;;
        _) match_rule="${opt_value}" ;;
    esac

    local clean_page=$(man "$base_cmd" 2>/dev/null | col -b)

 local jump_line=""
    if [[ -n "$match_rule" ]]; then
        jump_line=$(printf "%s" "$clean_page" | grep -n -m1 -E "$match_rule" | cut -d: -f1)
    fi

    local pager_cmd=(${(z)pager}) 
    if [[ -n "$jump_line" ]]; then
        if [[ "$pager" == bat* ]]; then
            pager_cmd+=("--pager=less -R +$((jump_line + offset))")
        else
            pager_cmd+=("+$((jump_line + offset))")
        fi
    fi

    printf "%s" "$clean_page" | "${pager_cmd[@]}"

    zle reset-prompt
}
