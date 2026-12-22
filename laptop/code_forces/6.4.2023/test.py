##This program will allow a user to insert random numbers into the program, and calculate     the sum of those numbers

#Get Input Numbers
inputNumbers = input("Please input the numbers you would like to add here: ")

#Write the numbers to a file
file = open('numbers.txt', 'w')
file.write(str(inputNumbers))
file.close()

#Read the numbers from the file and calculate the sum
# file.read(str("numbers.txt"))
theSum = 0
for line in inputNumbers:
    line = line.strip()
    number = int(line)
    theSum += number
print("The sum is", theSum)