# 3. Find all the possible quadratic equation roots using case.

echo "A quadratic equation is of the form ax^2 + bx + c"
echo "Enter a, b, c:"
read a b c

# Check if a is zero
[ "$a" -eq 0 ] && echo "Not a quadratic equation" && exit 1

# Discriminant
d=$((b*b - 4*a*c))
echo "Discriminant D = $d"

case $( [ "$d" -gt 0 ] && echo pos || ( [ "$d" -eq 0 ] && echo zero || echo neg ) ) in
  pos)
    echo "Real and different roots"
    x1=$(echo "scale=2; (-$b - sqrt($d)) / (2*$a)" | bc -l)
    x2=$(echo "scale=2; (-$b + sqrt($d)) / (2*$a)" | bc -l)
    echo "x1 = $x1"
    echo "x2 = $x2"
    ;;
  zero)
    echo "Real and same root"
    x=$(echo "scale=2; -$b / (2*$a)" | bc -l)
    echo "x = $x"
    ;;
  neg)
    echo "Imaginary roots"
    real=$(echo "scale=2; -$b / (2*$a)" | bc -l)
    imag=$(echo "scale=2; sqrt($d * -1) / (2*$a)" | bc -l)
    echo "x1 = $real - ${imag}i"
    echo "x2 = $real + ${imag}i"
    ;;
esac
