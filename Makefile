all: bin/testBSTreeDict

bin/testBSTreeDict: testBSTreeDict.cpp BSTreeDict.h Dict.h BSNode.h TableEntry.h
	mkdir -p bin
	g++ -o bin/testBSTreeDict testBSTreeDict.cpp
clean:
	rm -rf bin *.gch
