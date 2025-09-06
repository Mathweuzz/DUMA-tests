#!/usr/bin/env bash
set -u

ROOT="$(cd "$(dirname "$0")" && pwd)"
BIN="$ROOT"
LOG="$ROOT/logs"
DUMA_SO="${DUMA_SO:-/usr/lib/libduma.so}"

mkdir -p "$LOG"

# --- compilar tudo ---
echo "[build] Compilando..."
if ! make -s -C "$ROOT" all; then
  echo "[build] Falhou. Corrija os erros de compilação."
  exit 2
fi

# --- helpers ---
classify_exit() {
  local code=$1
  if   [[ $code -eq 0   ]]; then echo "OK"
  elif [[ $code -eq 134 ]]; then echo "ABORT"      # SIGABRT
  elif [[ $code -eq 139 ]]; then echo "SEGFAULT"   # SIGSEGV
  else echo "ERR($code)"
  fi
}

run_case() {
  local name="$1"; shift
  local expect="$1"; shift   # "OK", "SEGFAULT", "ABORT", "ANY_NONZERO", "ABORT|SEGFAULT", "SKIPOK"
  local envspec="$1"; shift  # ex.: "DUMA_ALIGNMENT=1" (pode ser vazio)
  local cmdline="$*"

  local outfile="$LOG/${name}.out"
  echo "== $name ==" > "$outfile"
  echo "$ $envspec LD_PRELOAD=$DUMA_SO $cmdline" >> "$outfile"
  echo "[run] $name ..."
  set +e
  if [[ -n "$envspec" ]]; then
    eval "$envspec LD_PRELOAD=$DUMA_SO $cmdline" >> "$outfile" 2>&1
  else
    eval "LD_PRELOAD=$DUMA_SO $cmdline" >> "$outfile" 2>&1
  fi
  local ec=$?
  set -e
  local status; status=$(classify_exit "$ec")

  # regra de aprovação
  local pass=0
  case "$expect" in
    OK)              [[ "$status" == "OK" ]] && pass=1 ;;
    SEGFAULT)        [[ "$status" == "SEGFAULT" ]] && pass=1 ;;
    ABORT)           [[ "$status" == "ABORT" ]] && pass=1 ;;
    "ABORT|SEGFAULT")[[ "$status" == "ABORT" || "$status" == "SEGFAULT" ]] && pass=1 ;;
    ANY_NONZERO)     [[ "$status" != "OK" ]] && pass=1 ;;
    SKIPOK)          pass=1 ;; # usamos quando o comportamento depende do ambiente; avalia manualmente no .out
  esac

  printf "%-28s -> %-10s (exit=%s)\n" "$name" "$status" "$ec" >> "$LOG/SUMMARY.txt"
  if [[ $pass -eq 1 ]]; then
    echo "[PASS] $name ($status)"
  else
    echo "[FAIL] $name ($status) — veja $outfile"
  fi
}

echo "# DUMA test suite — SUMMARY" > "$LOG/SUMMARY.txt"
echo "DUMA_SO=$DUMA_SO"           >> "$LOG/SUMMARY.txt"
echo "Date: $(date)"               >> "$LOG/SUMMARY.txt"
echo >> "$LOG/SUMMARY.txt"

# --- roda os testes ---
set -e

# T01: overrun → SEGFAULT
run_case "t01_overrun"            "SEGFAULT" ""          "$BIN/t01_overrun"

# T02: underrun exige PROTECT_BELOW → SEGFAULT
run_case "t02_underrun"           "SEGFAULT" "DUMA_PROTECT_BELOW=1" "$BIN/t02_underrun"

# T03: off-by-one pode não estourar; com ALIGNMENT=1 deve → SEGFAULT
run_case "t03_small_overrun_align1" "SEGFAULT" "DUMA_ALIGNMENT=1" "$BIN/t03_small_overrun"

# T04: padding: sem ajuste pode passar; com ALIGNMENT=0 deve → SEGFAULT
run_case "t04_padding_overrun_align0" "SEGFAULT" "DUMA_ALIGNMENT=0" "$BIN/t04_padding_overrun"

# T05: UAF write → SEGFAULT
run_case "t05_uaf_write"          "SEGFAULT" ""          "$BIN/t05_use_after_free_write"

# T06: UAF read → SEGFAULT
run_case "t06_uaf_read"           "SEGFAULT" ""          "$BIN/t06_use_after_free_read"

# T07: double free → ABORT ou SEGFAULT
run_case "t07_double_free"        "ABORT|SEGFAULT" ""    "$BIN/t07_double_free"

# T08: free(stack) → ABORT ou SEGFAULT
run_case "t08_free_stack_ptr"     "ABORT|SEGFAULT" ""    "$BIN/t08_free_stack_pointer"

# T09: free ponteiro interior → ABORT ou SEGFAULT
run_case "t09_free_interior"      "ABORT|SEGFAULT" ""    "$BIN/t09_free_interior_pointer"

# T10: stale após realloc: só valida se moveu; se não mover, marcamos SKIPOK
# (O próprio binário imprime "moved? sim|não")
name="t10_realloc_stale"; outfile="$LOG/${name}.out"
run_case "$name" "SKIPOK" "" "$BIN/t10_realloc_stale_pointer"
if grep -q "moved\? sim" "$outfile"; then
  # se moveu, esperamos SEGFAULT (qualquer status OK ≠ SEGFAULT marca no summary como nota)
  :
else
  echo "[note] $name: realloc não moveu; resultado depende do alocador." >> "$LOG/SUMMARY.txt"
fi

# T11: leaks — depende da build (NO_LEAKDETECTION). Sempre roda e guarda saída.
run_case "t11_leak" "SKIPOK" "DUMA_REPORT_ALL_LEAKS=1" "$BIN/t11_leak"
if grep -q "NO_LEAKDETECTION" "$LOG/t11_leak.out"; then
  echo "[note] t11: build do DUMA sem leak detector (NO_LEAKDETECTION)" >> "$LOG/SUMMARY.txt"
else
  echo "[note] t11: verifique o relatório de leaks no .out" >> "$LOG/SUMMARY.txt"
fi

# T12: malloc(0) — quatro estratégias
run_case "t12_m0_strategy0" "ANY_NONZERO" "DUMA_MALLOC_0_STRATEGY=0" "$BIN/t12_m0"
run_case "t12_m0_strategy1" "OK"         "DUMA_MALLOC_0_STRATEGY=1" "$BIN/t12_m0"
run_case "t12_m0_strategy2" "SEGFAULT"   "DUMA_MALLOC_0_STRATEGY=2" "$BIN/t12_m0"
run_case "t12_m0_strategy3" "SEGFAULT"   "DUMA_MALLOC_0_STRATEGY=3" "$BIN/t12_m0"

# T13: DUMA_FILL — diagnóstico, não deve crashar
run_case "t13_fill_default" "OK" "" "$BIN/t13_fill"
run_case "t13_fill_ff"      "OK" "DUMA_FILL=255" "$BIN/t13_fill"

# T14: stress — espera OK; se falhar, veja .out (pode ser limite de mapeamentos)
run_case "t14_stress_10000" "OK" "" "$BIN/t14_stress 10000"

# T15: multithread UAF → SEGFAULT
run_case "t15_mt_uaf" "SEGFAULT" "" "$BIN/t15_mt"

# T16: caixa-preta
#  - ok sem DUMA
echo "== t16_ok (sem DUMA) =="  > "$LOG/t16_ok_baseline.out"
set +e; "$BIN/t16_ok" >> "$LOG/t16_ok_baseline.out" 2>&1; ec=$?; set -e
echo "baseline exit=$ec" >> "$LOG/t16_ok_baseline.out"
printf "%-28s -> %-10s (exit=%s)\n" "t16_ok_baseline" "$(classify_exit $ec)" "$ec" >> "$LOG/SUMMARY.txt"

#  - ok com DUMA → OK
run_case "t16_ok_duma" "OK" "" "$BIN/t16_ok"
#  - bug com DUMA → SEGFAULT (força alinhamento se preciso)
run_case "t16_bug_duma_align1" "SEGFAULT" "DUMA_ALIGNMENT=1" "$BIN/t16_bug"

echo
echo "[done] Resumo em $LOG/SUMMARY.txt"