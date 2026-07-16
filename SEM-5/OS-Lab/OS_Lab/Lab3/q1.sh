# 1. Find whether the given number is even or odd.

echo "Enter number: "
read num
if [ $((num % 2)) -eq 0 ]; then #keep space inside [] brackets
	echo "Even Number"
else 
	echo "Odd Number"
fi
