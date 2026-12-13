#include<iostream>
#include<sstream>
#include<string>

#include "XmlFileSerializer.hpp"

using namespace std;

const char XmlFileSerializer::READ = 'R';
const char XmlFileSerializer::WRITE = 'W';

XmlFileSerializer(const string& fn, char m, const string& cn = "entities"){
	fileName = fn;
	mode = m;

	if(mode == WRITE){
		collectionName = cn;

		file.open(fileName, ios::out);

		file << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>" << endl;
		file << "<" << collectionName << ">" << endl;
	}
	else if(mode == READ){
		file.open(fileName, ios::in);

		string line;

		file >> line;
		file >> line;
		collectionName = line.substr(1, line.size() - 2);
	}
}