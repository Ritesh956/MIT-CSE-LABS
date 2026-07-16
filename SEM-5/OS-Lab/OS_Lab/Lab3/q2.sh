# 2. Print the first ‘n’ odd numbers.

echo "Enter number: "
read num
i=1
echo The first n odd numbers are 
while [ $i -le $num ]; do
	echo $i
	i=`expr $i + 2`
done