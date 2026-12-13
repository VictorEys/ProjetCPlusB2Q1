#ifndef XMLFILESERIALIZER_H
#define XMLFILESERIALIZER_H

#include <iostream>
using namespace std;

#include "XmlFileSerializerException.h"

template<typename T>
class XmlFileSerializer{
private:
	fstream		file;
	string 		filename;
	char 		mode;
	string 		collectionName;

public:
	static const char READ;
	static const char WRITE;
	
	XmlFileSerializer() = delete;
	XmlFileSerializer(const string& fn, char m, const string& cn = "entities");
	XmlFileSerializer(const XmlFileSerializer& fs) = delete;
	~XmlFileSerializer();
};

#include "XmlFileSerializer.ipp"
#endif