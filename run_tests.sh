verbose=0
if [ "$1" == "-v" ]; then verbose=1; shift; fi
prefix="$1"
pass=0; fail=0; failed=""
for inp in tests/testcases/${prefix}*-input.txt; do
    base="${inp%-input.txt}"
    name=$(basename "$base")
    if ./lab6 < "$inp" | diff "${base}-output.txt" - > /tmp/lab6_diff.txt; then
        pass=$((pass+1))
    else
        fail=$((fail+1)); failed="$failed $name"
        [ $verbose -eq 1 ] && { echo "=== $name ==="; cat /tmp/lab6_diff.txt; }
    fi
done
echo "Passed: $pass   Failed: $fail"
[ $fail -gt 0 ] && echo "Failing:$failed"
exit 0
