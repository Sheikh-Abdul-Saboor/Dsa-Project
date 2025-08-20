#include <iostream>
using namespace std;

class CircularQueue {
private:
	char* queue;
	int size;
	int frontIdx;
	int rearIdx;
	int count;

public:
	CircularQueue() {
		this->size = 2;
		this->queue = new char[2];
		this->frontIdx = -1;
		this->rearIdx = -1;
		this->count = 0;
	}

	bool isFull() {
		return count == size;
	}

	bool isEmpty() {
		return count == 0;
	}


	char getFront() {
		if (!isEmpty()) {
			return queue[frontIdx];
		}
		else {
			cout << "Queue is Empty " << endl;
			return char();
		}
	}

	char getRear() {
		if (!isEmpty()) {
			return queue[rearIdx];
		}
		else {
			cout << "Queue is Empty " << endl;
			return char();
		}
	}

	void enQueue(int data) {


		if (isEmpty())
		{
			frontIdx = rearIdx = 0;
		}
		else {
			rearIdx = (rearIdx + 1) % size;
		}

		queue[rearIdx] = data;
		count++;

	}

	void deQueue() {

		if (isEmpty())
		{
			return;
		}

		frontIdx = (frontIdx + 1) % size;
		count--;
		if (count == 0)
		{
			frontIdx = rearIdx = -1;
		}
	}

	void display() {

		for (int i = 0; i < count; i++)
		{
			int idx = (frontIdx + i) % size;
			cout << queue[idx] << " ";
		}
		cout << endl;
	}

	~CircularQueue() {
		delete[] queue;
	}
};
template <typename Type>
class Stack {
private:
	Type* stack;
	int size;
	int top;
public:

	Stack() {
		this->size = 50;
		this->top = -1;
		this->stack = new Type[size];
	}

	Stack(int size) {
		this->size = size;
		this->top = -1;
		this->stack = new Type[size];
	}

	~Stack() {
		delete[] this->stack;
	}

	bool isFull() {
		if (this->top == size - 1)
		{
			return true;
		}
		else {
			return false;
		}
	}

	bool isEmpty() {
		if (this->top == -1)
		{
			return true;
		}
		else {
			return false;

		}
	}

	void push(Type d) {
		if (!isFull())
		{
			stack[++top] = d;
		}
		else
		{
			cout << "Stack is already full" << endl;
		}
	}

	Type pop() {
		if (!isEmpty())
		{
			return stack[top--];
		}
		else {
			cout << "Stack is already empty" << endl;
			return Type();
		}
	}

	void display() {
		for (int i = 0; i <= top; i++)
		{
			cout << stack[i] << " ";
		}
	}

	Type topElem()
	{
		return stack[top];
	}
};
class CheckerNode
{
public:
	char piece;
	int rowN;
	int colN;
	CheckerNode* next;
	CheckerNode(char piece, int rowN, int colN) {
		this->piece = piece;
		this->rowN = rowN;
		this->colN = colN;
		this->next = nullptr;
	}
};

class Move {
public:
	int fromR;
	int fromC;
	int toR;
	int toC;
	Move(int fromR, int fromC, int toR, int toC) {
		this->fromR = fromR;
		this->fromC = fromC;
		this->toR = toR;
		this->toC = toC;

	}
};

class CheckerPiecesList
{
public:
	CheckerNode* Head;
	CheckerPiecesList() {
		Head = nullptr;
	}
	void addChecker(char piece, int rowN, int colN) {

		CheckerNode* newChecker = new CheckerNode(piece, rowN, colN);
		if (Head == nullptr)
		{
			Head = newChecker;
			return;
		}

		if (Head->next == nullptr)
		{
			Head->next = newChecker;
			return;
		}

		CheckerNode* temp = this->Head;

		while (temp->next != nullptr)
		{
			temp = temp->next;
		}

		temp->next = newChecker;
	}


	int countChecker()
	{
		int count = 0;
		CheckerNode* temp = this->Head;
		while (temp != nullptr)
		{
			count++;
			temp = temp->next;
		}
		return count;
	}

	void removeChecker(char piece, int row, int col) {

		CheckerNode* curr = this->Head;
		CheckerNode* prev = nullptr;

		while (curr != nullptr)
		{
			if (curr->piece == piece && curr->rowN == row && curr->colN)
			{
				if (prev != nullptr)
				{
					prev->next = curr->next;
					delete curr;
					return;
				}
				else {
					Head = curr->next;
				}

			}
			prev = curr;
			curr = curr->next;
		}

	}
	void display() {

		CheckerNode* temp = this->Head;
		while (temp != nullptr)
		{
			cout << temp->piece << " " << temp->rowN << " " << temp->colN << " " << endl;
			temp = temp->next;
		}
	}
};

class Checkers {
private:
	char checkersBoard[8][8];
	CheckerPiecesList whiteCheckers;
	CheckerPiecesList blackCheckers;
	CircularQueue playerTurn;
	Stack<Move*> undoStack;
public:
	Checkers() {
		boardSetup();
		setQueue();
	}
	void boardSetup() {

		for (int i = 0; i < 8; i++)
		{
			for (int j = 0; j < 8; j++)

			{
				if (i % 2 == 0)
				{
					if (j % 2 != 0)
					{
						checkersBoard[i][j] = '.';
					}
					else {
						checkersBoard[i][j] = '-';
					}

				}
				else {

					if (j % 2 == 0)
					{
						checkersBoard[i][j] = '.';
					}
					else {
						checkersBoard[i][j] = '-';
					}
				}
			}
		}

		// setting up black checkers 

		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 8; j++)
			{
				if (checkersBoard[i][j] == '.')
				{
					blackCheckers.addChecker('b', i, j);
					checkersBoard[i][j] = 'b';
				}
			}
		}

		// setting up white checkers

		for (int i = 5; i < 8; i++)
		{
			for (int j = 0; j < 8; j++)
			{
				if (checkersBoard[i][j] == '.')
				{
					whiteCheckers.addChecker('w', i, j);
					checkersBoard[i][j] = 'w';
				}
			}
		}


	}
	void displayBoard() {
		cout << "  " << '0' << ' ' << '1' << ' ' << '2' << ' ' << '3' << ' ' << '4' << ' ' << '5' << ' ' << '6' << ' ' << '7' << ' ' << endl;
		for (int i = 0; i < 8; i++)
		{
			cout << i << " ";
			for (int j = 0; j < 8; j++)
			{
				cout << checkersBoard[i][j] << " ";
			}
			cout << endl;
		}

	}
	void setQueue() {
		playerTurn.enQueue('w');
		playerTurn.enQueue('b');
	}

	char getTurn() {
		char player = playerTurn.getFront();
		playerTurn.deQueue();
		playerTurn.enQueue(player);
		return player;

	}
	string gameWin()
	{
		if (blackCheckers.countChecker() == 0)
		{
			return "playerWhite";
		}
		if (whiteCheckers.countChecker() == 0)
		{
			return "playerBlack";
		}
		return "noWin";
	}

	bool checkWin() {
		string win = gameWin();
		if (win != "noWin")
		{
			return true;
		}
		return false;
	}

	void playMove() {
		char currPlayer = getTurn();
		int fromRow, fromCol, toRow, toCol;
		char opponent = ' ';
		if (currPlayer == 'w')
		{
			opponent = 'b';
		}
		if (currPlayer == 'b')
		{
			opponent = 'w';
		}

		cout << "Player " << currPlayer << "'s turn." << endl;
		cout << "Enter:  fromRow  fromColumn toRow toCol  ";
		cin >> fromRow >> fromCol >> toRow >> toCol;

		if (fromRow < 0 || fromRow >= 8 || fromCol < 0 || fromCol >= 8 || toRow < 0 || toRow >= 8 || toCol < 0 || toCol >= 8)
		{
			cout << "INVALID MOVE" << endl;
			return;
		}

		if (checkersBoard[fromRow][fromCol] != currPlayer || checkersBoard[toRow][toCol] != '.') {
			if (checkersBoard[fromRow][fromCol] != currPlayer)
			{
				cout << "Invalid move: Its not your Checker" << endl;
				return;
			}
			if (checkersBoard[toRow][toCol] != '.')
			{
				cout << "Invalid move: Your destination is not empty." << endl;
				return;
			}

		}

		int rowDiff = toRow - fromRow;
		int colDiff = toCol - fromCol;

		// code for digonal movemnt check;
		if ((rowDiff == 1 || rowDiff == -1) && (colDiff == 1 || colDiff == -1)) {
			checkersBoard[toRow][toCol] = currPlayer;
			checkersBoard[fromRow][fromCol] = '.';
			Move* newMove = new Move(fromRow, fromCol, toRow, toCol);
			undoStack.push(newMove);

		}
		else if ((rowDiff == 2 || rowDiff == -2) && (colDiff == 2 || colDiff == -2)) {

			int mRow = fromRow + rowDiff / 2;
			int mCol = fromCol + colDiff / 2;
			if (checkersBoard[mRow][mCol] == opponent) {
				// Capturing opponent checeker
				checkersBoard[toRow][toCol] = currPlayer;
				checkersBoard[fromRow][fromCol] = '.';
				checkersBoard[mRow][mCol] = '.';

				// Removing  captured checker from opponent’s list
				if (opponent == 'w') {
					whiteCheckers.removeChecker('w', mRow, mCol);
				}
				else
				{
					blackCheckers.removeChecker('b', mRow, mCol);
				}

				Move* newMove = new Move(fromRow, fromCol, toRow, toCol);
				undoStack.push(newMove);
				cout << "Captured opponent's piece! " << endl;
			}
			else {
				cout << "Invalid capture: no opponent's piece in the middle." << endl;
			}
		}
		else {
			cout << "Invalid move: only 1-step or 2-step diagonal allowed." << endl;
		}
	}

	void undoMove() {
		if (undoStack.isEmpty())
		{
			cout << "Nothing to Undo, No move played! " << endl;
			return;
		}
		Move* undoMove = undoStack.topElem();
		undoStack.pop();
		checkersBoard[undoMove->fromR][undoMove->fromC] = checkersBoard[undoMove->toR][undoMove->toC];
		checkersBoard[undoMove->toR][undoMove->toC] = '.';
	}
};


int main() {
	cout << "CHECKERS GAME BY HARIS TECHNOLOGIES" << endl;
	cout << endl;

	Checkers harisCheckers;
	int fromRow = -1;
	int fromCol = -1;
	int toRow = -1;
	int toCol = -1;
	int choice;
	do
	{
		harisCheckers.displayBoard();
		cout << "1.Play Move , 2.Undo your Move , 3. Exit the game :";;
		cin >> choice;
		if (harisCheckers.checkWin()) {
			string winner = harisCheckers.gameWin();
			cout << "Congartulations! " << winner << "wins the game! " << endl;
			break;
		}
		switch (choice)
		{
		case 1: {
			harisCheckers.playMove();
			break;
		}
		case 2: {
			harisCheckers.undoMove();
			break;
		}
		case 3: {
			cout << "Game Exited, Better Come Next Time" << endl;
			break;
		}
		default: {
			cout << "Choosed Invalid Option!" << endl;
			break;
		}

		}
	} while (choice != 3);
	return 0;

}
