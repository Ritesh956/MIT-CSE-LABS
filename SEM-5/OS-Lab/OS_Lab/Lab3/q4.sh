# 4. Find the factorial of a given number.

echo "Enter a number: "
read n
fact=1
for((i=1;i<=n;i++)) do
	fact=$((fact*i));
done
echo Factorial of the number is $fact.
