# IN CLASS TEST 2 PART 2 [of 3]
# Note: you should NOT use input() or print() (other than for your own debugging purposes)
# Use the functions arguments as input and return values as output

# This section involves writing some more substantial functions focusing on grades from 2:2 -> 2:1 
# First class is possible by completing only part 1 and 2 but requires high accuracy
# --------------------------------------------------------------------------------

# --------------------------------------------------------------------------------
# implement a function that takes a string as an argument and returns the number of vowels in the string.
# it should count both upper and lower case values
# you can assume input will always be a string
def count_vowels(s):
    vowels = set("aeiouAEIOU")
    count = 0
    for ch in s:
        if ch in vowels:
            count += 1
    return count


# --------------------------------------------------------------------------------
# implement a function that takes a list of numbers and returns the largest value in that list
# you can assume input will always be a list of numbers
def largest_found(lst):
    largest = lst[0]
    for num in lst:
        if num > largest:
            largest = num
    return largest
# --------------------------------------------------------------------------------
# implement a function that takes a 2D list of strings and a string to search for.
# The function should return a tuple of the string it found and the number of times it found it (number first then string). 
# If nothing is found it should still return the strigng that it searched for and indicate that it was found 0 times in the tuple.
# you can assume input will always be a list of strings but target may also be a number.
# If a number is provided for target you should search for the string representation of that number in the list of strings.
def find(lst, target):
    target_str = str(target)  # works for strings or numbers
    count = 0
    for row in lst:
        for item in row:
            if item == target_str:
                count += 1
    return (count, target_str)  # (number first, then string)


# --------------------------------------------------------------------------------
# write a function that given a 2d array of strings (representing a tic tac toe board), checks to see if a player won
# The function should return 'x' or 'o' for a respective winner, 'tie' if there is no win possible 
# and '' (empty string) if there is no winner but play can still continue
# (the grid argument is a 2d list where 'x' and 'o' are used to represent player moves and available spaces are ' ')
# Bonus: for additional marks your function should also work where empty spaces in the grid are represented by numbers 1-9 not just an empty space
def check_win(grid):
    # Convert grid cells to 'x', 'o', or '' (empty). Works for ' ' or 1-9 empties.
    g = []
    for row in grid:
        new_row = []
        for cell in row:
            c = str(cell).strip().lower()
            if c == 'x' or c == 'o':
                new_row.append(c)
            else:
                new_row.append('')  # empty space (including ' ' or '1'-'9')
        g.append(new_row)

    # All possible winning lines (3 rows, 3 cols, 2 diagonals)
    lines = [
        [g[0][0], g[0][1], g[0][2]],
        [g[1][0], g[1][1], g[1][2]],
        [g[2][0], g[2][1], g[2][2]],
        [g[0][0], g[1][0], g[2][0]],
        [g[0][1], g[1][1], g[2][1]],
        [g[0][2], g[1][2], g[2][2]],
        [g[0][0], g[1][1], g[2][2]],
        [g[0][2], g[1][1], g[2][0]],
    ]

    # Check winner
    for line in lines:
        if line[0] != '' and line[0] == line[1] == line[2]:
            return line[0]  # 'x' or 'o'

    # No winner: decide tie vs continue
    any_empty = any(cell == '' for row in g for cell in row)
    return '' if any_empty else 'tie'