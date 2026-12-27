#ifndef XMLFILESERIALIZER_H
#define XMLFILESERIALIZER_H

#include <iostream>
#include <fstream>
using namespace std;
#include "XmlFileSerializerException.h"

template<typename T>
class XmlFileSerializer{
private:
	fstream	file;
	string 	filename;
	char 	mode;
	string 	collectionName;

public:
	static const char READ;
	static const char WRITE;
	
	XmlFileSerializer() = delete;
	XmlFileSerializer(const string& fn, char m, const string& cn = "entities");
	XmlFileSerializer(const XmlFileSerializer& fs) = delete;
	~XmlFileSerializer();

	string getFilename() const;
	string getCollectionName() const;
	bool isReadable() const;
	bool isWritable() const;

	void write(const T& val);
	T read();

	XmlFileSerializer<T>& operator=(const XmlFileSerializer<T>&) = delete;
};

#include "XmlFileSerializer.ipp"
#endif