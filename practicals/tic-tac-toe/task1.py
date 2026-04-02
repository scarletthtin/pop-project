# simple programs level 1
# Tic Tac Toe game in Python
# Implement the functions below to make the game playable on the CLI
# You can run this file to play, run test-task1.py to test functions

# Hint: take a number to represent the players placement in the grid
# Hint: Use input (the game should be interactive)
#  1 | 2 | 3
# ---+---+---
#  4 | 5 | 6
# ---+---+---
#  7 | 8 | 9

# Hint: represent the player with a variable storing a string, 'x' or 'o' 
# These can easily be used to replace the space in our 2d list board

# Hint: consider how different inputs might also break the game


# We start with a 2d list to work with...
# the values are strings with a single space character
# this provides a good 'model' of the data in this game
board = [
    [' ', ' ' , ' '],
    [' ', ' ' , ' '],
    [' ', ' ' , ' '],
]

# Function to print the game board
# You can choose how you wish to display this!
def print_board():
    pass

# Function to check if a player has won
# The current player should be provided as an argument
def check_win(player):
    pass

# Function to check if the game is a draw
def check_draw():
    pass

# a function that takes the current position
def check_valid_placement(placement_position):
    pass

# Main game loop
def play_game():

    # Set current player

    # Loop the Game
        # print board
        # get players placement (using input() function!)

        # update board with move

        # check for win        
        # check for draw        
        # flip players

if __name__ == '__main__':
    play_game()