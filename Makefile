all: bin/testBSTree

bin/testBSTree: testBSTree.cpp BSTree.h BSNode.h
	mkdir -p bin
	g++ -o bin/testBSTree testBSTree.cpp
clean:
	rm -rf bin *.gch
