CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

OBJ = BinaryNode.o BinarySearchTree.o Queue.o main.o

all: bst

bst: $(OBJ)
	$(CXX) $(CXXFLAGS) -o bst $(OBJ)

BinaryNode.o: BinaryNode.cpp BinaryNode.h
	$(CXX) $(CXXFLAGS) -c BinaryNode.cpp

Queue.o: Queue.cpp Queue.h BinaryNode.h
	$(CXX) $(CXXFLAGS) -c Queue.cpp

BinarySearchTree.o: BinarySearchTree.cpp BinarySearchTree.h BinaryNode.h Queue.h
	$(CXX) $(CXXFLAGS) -c BinarySearchTree.cpp

main.o: main.cpp BinarySearchTree.h BinaryNode.h
	$(CXX) $(CXXFLAGS) -c main.cpp

clean:
	rm -f $(OBJ) bst
