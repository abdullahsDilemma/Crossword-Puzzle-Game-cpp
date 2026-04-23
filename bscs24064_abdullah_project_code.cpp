#include <iostream>
#include <string>
#include <ctime> // for calculating start and end time
#include <cstdlib>
#include <windows.h> //I USED THIS LIBRARY FOR ADDING COLOURS FOR CORRECT AND WRONG ANSWERS, 
                      //and for sleep function and cls (which clears screen)

using namespace std;

const int gridSize = 7;

char controlGrid[gridSize][gridSize] = {
	{'B','A','N','A','N','A','+'},
	{'E','+','+','+','+','+','+'},  //i hardcoded a 7x7 array as the grid and added three words
	{'E','+','+','+','+','+','+'},
	{'+','+','C','A','T','+','+'},   // + for empty spaces, and - for indexes where the letter has to be added in the polayer grid
	{'+','+','+','+','+','+','+'},
	{'+','+','+','+','+','+','+'},
	{'+','+','+','+','+','+','+'}
};


char playerGrid[gridSize][gridSize]; //
bool filledGrid[gridSize][gridSize];

void initializeGrids()         //this function initializes the grid
{
	for (int i = 0; i < gridSize; i++)
	{
		for (int j = 0; j < gridSize; j++)   //it checks and compares the indexes, if there is +,
			                              //it will initialize the player grid with +
		{
			if (controlGrid[i][j] != '+')  // this is done by the help of a bool array
			{
				filledGrid[i][j] = true;
				playerGrid[i][j] = '-';
			}
			else
			{
				filledGrid[i][j] = false;
				playerGrid[i][j] = '+';
			}
		}
	}
}

void displayGrid() {
	cout << endl;
	cout << "CROSSWORD PUZZLE -- GOOD LUCK !!" << endl;
	for (int i = 0; i < gridSize; i++)
	{
		for (int j = 0; j < gridSize; j++)  // this function simply displays the grid, and because i made the arrays global, i dont need to pass by reference
		{
			cout << playerGrid[i][j] << " ";
		}
		cout << endl << endl;
	}
}


void showClues()
{
	cout << "CLUES: " << endl;
	cout << endl;  // this funcion shows clues ;)

	cout << "1. Across - Row 0: A long yellow fruit"<<endl;
	cout << "2. Down   - Col 0: An insect that makes honey" << endl;
	cout << "3. Across - Row 3, starts at Col 2: A small pet" << endl;
	cout << endl;
}



void input() {
	string answer;
	string userChoice;
	bool correct;                          // this function takes input from user and then compares it with the actual correct answer, if it is correct, the word is stored in the playergrid  array
	                                       //otherwisw it prompts the user to re enter

	correct = false;
	while (!correct) {
		cout << "\nEnter your answer for 1 Across (or type 'hint'): ";
		cin >> answer;

		if (answer == "hint") {
			cout << "Hint: It's a long yellow fruit." << endl;
			continue;
		}

		if (answer == "BANANA" || answer == "banana") { // i tried to make this part as interactive as possible by adding green coloured text if the answer is correct, and red colour text if answer is wrong 
			system("color 0A"); //(green)                       //color 0A is green, and color 0C is red, for wrong answers. 
			cout << "Correct!\n";                        
			Beep(750, 500); //i used beep for making a beep sound whenever a correct answer is entered. Ofcourse i searched these on the internet, to make the game interactive.
			for (int i = 0; i < 6; i++)
				playerGrid[0][i] = answer[i];
			correct = true;
		}
		else {
			system("color 0C");//( red )
			cout << "Incorrect. Try again? (y/n): ";
			Beep(400, 200);
			Beep(300, 200);  // i mixed the three beep sounds to make it a funny error sound. 
			Beep(200, 300);
			cin >> userChoice;
			if (userChoice != "y" && userChoice != "Y")
				break;
		}
		Sleep(1000);  //i used sleep(1000) to make it more interactive , by pausing the program and providing better experience
		system("cls"); //cls clears screen 
		displayGrid();
	}

	correct = false;
	while (!correct) {
		cout << "\nNow guess 2 Down (or type 'hint'): ";
		cin >> answer;

		if (answer == "hint") {
			cout << "Hint: An insect that makes honey." << endl;
			continue;
		}

		if (answer == "BEE" || answer == "bee") {
			system("color 0A");
			cout << "Correct!\n";
			Beep(750, 500);
			for (int i = 0; i < 3; i++)
				playerGrid[i][0] = answer[i];
			correct = true;
		}
		else {
			system("color 0C");
			cout << "Incorrect. Try again? (y/n): ";
			Beep(400, 200);
			Beep(300, 200);
			Beep(200, 300);
			cin >> userChoice;
			if (userChoice != "y" && userChoice != "Y")
				break;
		}
		Sleep(1000);
		system("cls");
		displayGrid();
	}


	correct = false;
	while (!correct) {
		cout << "\nFinally, guess 3 Across (or type 'hint'): ";
		cin >> answer;

		if (answer == "hint") {
			cout << "Hint: A common small pet that says meow." << endl;
			continue;
		}

		if (answer == "CAT" || answer == "cat") {
			system("color 0A");
			cout << "Correct!\n";
			Beep(750, 500);
			for (int i = 0; i < 3; i++)
				playerGrid[3][i + 2] = answer[i];
			correct = true;
		}
		else {
			system("color 0C");
			cout << "Incorrect. Try again? (y/n): ";
			Beep(400, 200);
			Beep(300, 200);
			Beep(200, 300);
			cin >> userChoice;
			if (userChoice != "y" && userChoice != "Y")
				break;
		}
		Sleep(1000);
		system("cls");
		displayGrid();
	}

	system("color 07");
}


void showResult()
{                       //this function basically checks the answers. this is done by extracting the words from playerGrid array
	                    // and then compares it to the correct answer. If the answer is correct, it incremements the correct variable.
	                    // then it displays the score. 
	int correct = 0;
	string firstWord, secondWord, thirdWord;

	for (int i = 0; i < 6; i++)
	{
		firstWord += playerGrid[0][i];
	}
	if (firstWord == "BANANA" || firstWord == "banana")
	{
		correct++;
	}

	for (int i = 0; i < 3; i++)
	{
		secondWord += playerGrid[i][0];
	}
	if (secondWord == "BEE" || secondWord == "bee")
	{
		correct++;
	}
	for (int i = 0; i < 3; i++)
	{
		thirdWord += playerGrid[3][i + 2];
	}
	if (thirdWord == "CAT" || thirdWord == "cat")
	{
		correct++;
	}
	cout << endl;
	system("color 65");
	cout << "YOUR RESULTS : " << endl;
	cout << endl;
	cout << "YOUR TOTAL SCORE : " << correct << " OUT OF 3" << endl;
	if (correct == 3)
	{
		
		cout << "\nSHABASH!! ALL ARE CORRECt" << endl;
	}
	else  if (correct == 2)
	{
		cout << "\nGood job. You are almost there" << endl;
	}
	else {
		cout << "\nKeep tryinh you can do it." << endl;
	}

	
}






int main()
{
	string name;
	system("Color 1F");
	cout << "------------------------------------------" << endl;
	cout << endl;
	cout << "WELCOME TO THE CROSSWORD PUZZLE CHALLENGE " << endl;
	cout << endl;
	cout << "------------------------------------------" << endl;
	cout << endl;
	cout << "Solve this puzzle with the helop of given clues" << endl;
	cout << "You will fill in words across (horizontally) and down (vertically)" << endl;
	cout << endl;
	cout << "Enter your name : " << endl;
	getline(cin, name);
	cout << "\nWelcome  " << name << " . Get ready to play the crossword Puzzle. " << endl;
	Sleep(1000);
	
	for (int i = 3; i > 0; --i) {
		cout << "Game starts in " << i << "..." << endl;
		Beep(750, 300);
		Sleep(1000);
	}
	system("cls");

	system("color 07");

	time_t startTime = time(0); // the interesting characteristic of this game is that it displays the time taken to complete
	                            // the game. I used the <ctime> library to do this, and learnt the syntax from google.


	initializeGrids();
	displayGrid();
	showClues();
	input();
	displayGrid();
	showResult();

	time_t endTime = time(0);

	double timeTaken = difftime(endTime, startTime);
	cout << endl;
	cout << "Time taken to complete the crossword puzzle : " << timeTaken << " seconds." << endl;

	return 0;
}