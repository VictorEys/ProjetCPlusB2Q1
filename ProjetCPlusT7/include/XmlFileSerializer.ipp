#include<iostream>
#include<sstream>
#include<string>

#include "XmlFileSerializer.hpp"
#include "XmlFileSerializerException.h"

using namespace std;

template<typename T>
const char XmlFileSerializer<T>::READ = 'R';
template<typename T>
const char XmlFileSerializer<T>::WRITE = 'W';

template<typename T>
XmlFileSerializer<T>::XmlFileSerializer(const string& fn, char m, const string& cn){
	filename = fn;
	mode = m;

	if(mode == WRITE){
		collectionName = cn;

		file.open(filename, ios::out);

		file << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>" << endl;
		file << "<" << collectionName << ">" << endl;
	}
	else if(mode == READ){
		file.open(filename, ios::in);
		if(!file.is_open())
			throw XmlFileSerializerException("Erreur : Fichier introuvable !", XmlFileSerializerException::FILE_NOT_FOUND);

		string line;

		getline(file, line);
		getline(file, line);
		collectionName = line.substr(1, line.size() - 2);
	}
}

template<typename T>
XmlFileSerializer<T>::~XmlFileSerializer(){
	if(mode == WRITE)
	{
		file << "</" << collectionName << ">" << endl;
	}

	file.close();
}

template<typename T>
string XmlFileSerializer<T>::getFilename() const{
	return filename;
}

template<typename T>
string XmlFileSerializer<T>::getCollectionName() const{
	return collectionName;
}

template<typename T>
bool XmlFileSerializer<T>::isReadable() const{
	return(mode == READ);
}

template<typename T>
bool XmlFileSerializer<T>::isWritable() const{
	return(mode == WRITE);
}

template<typename T>
void XmlFileSerializer<T>::write(const T& val){
	if(mode == READ)
	{
		throw XmlFileSerializerException("Erreur : Ecriture non autorisee !", XmlFileSerializerException::NOT_ALLOWED);
	}

	file << val << endl;
}

template<typename T>
T XmlFileSerializer<T>::read(){
	if(mode == WRITE)
		throw XmlFileSerializerException("Erreur : Lecture non autorisee !", XmlFileSerializerException::NOT_ALLOWED);
	

	string tmp;

	streampos pos = file.tellg();
	if(!(file >> tmp))
		throw XmlFileSerializerException("Fin du fichier atteint", XmlFileSerializerException::END_OF_FILE);
	if(tmp == "</" + collectionName + ">")
	{
		throw XmlFileSerializerException("Fin du fichier atteint", XmlFileSerializerException::END_OF_FILE);
	}

	file.seekg(pos);

	T val;
	if(!(file >> val))
		throw XmlFileSerializerException("Fin du fichier atteint", XmlFileSerializerException::END_OF_FILE);

	return val;
}