#!/bin/bash
# PreToolUse (Bash) hook: перед `git push` перевіряє, що кожна папка проєкту
# embedded_lesson_X_Y / embedded_homework_X_Y у коміті HEAD має рядок
# у таблиці README.md з того ж коміту. Якщо ні — блокує push і просить
# запустити скіл /readme-table.

input=$(cat)
cmd=$(printf '%s' "$input" | jq -r '.tool_input.command // ""')
printf '%s' "$cmd" | grep -qE '(^|[;&|[:space:]])git[[:space:]](.*[[:space:]])?push([[:space:]]|$)' || exit 0

cd "${CLAUDE_PROJECT_DIR:-$(pwd)}" || exit 0
readme=$(git show HEAD:README.md 2>/dev/null) || exit 0

missing=()
while IFS= read -r d; do
  case "$d" in
    embedded_lesson_*)   name="L $(echo "${d#embedded_lesson_}" | tr _ .)" ;;
    embedded_homework_*) name="HW $(echo "${d#embedded_homework_}" | tr _ .)" ;;
    *) continue ;;
  esac
  printf '%s\n' "$readme" | grep -qF "| $name |" || missing+=("$d ($name)")
done < <(git ls-tree -d --name-only HEAD)

[ ${#missing[@]} -eq 0 ] && exit 0

list=$(printf '%s, ' "${missing[@]}"); list=${list%, }
jq -n --arg r "git push заблоковано: у закоміченому README.md немає рядка для: $list. Запусти скіл /readme-table для кожної папки, закоміть README.md і повтори push." \
  '{hookSpecificOutput: {hookEventName: "PreToolUse", permissionDecision: "deny", permissionDecisionReason: $r}}'
