import random

# Step 1: Create word list
words = ["banana", "tiger", "chair", "table", "plant"]

# Step 2: Select random word
word = random.choice(words)

# # DEBUG (for learning purpose)
# print("DEBUG Word:", word)

# Step 3: Initialize variables
guessed_letters = []
attempts = 6
display_word = ["_"] * len(word)

print("\n🎮 Welcome to Hangman Game!")

# Step 4: Game loop
while attempts > 0 and "_" in display_word:

    print("\nWord:", " ".join(display_word))
    guess = input("Enter a letter: ").lower()

    # Step 5: Check repeated input
    if guess in guessed_letters:
        print("You already guessed that letter.")
        continue

    guessed_letters.append(guess)

    # Step 6: Check guess
    if guess in word:
        print("Correct guess!")

        # Reveal letters
        for i in range(len(word)):
            if word[i] == guess:
                display_word[i] = guess
    else:
        attempts -= 1
        print(f"Wrong guess! Attempts left: {attempts}")

# Step 7: Final Result
if "_" not in display_word:
    print("\n You WON! The word was:", word)
else:
    print("\n You LOST! The word was:", word)
    