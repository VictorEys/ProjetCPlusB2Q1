#include <iostream>
#include <string>
using namespace std;

#include "XmlFileSerializerException.h"

const int XmlFileSerializerException::NOT_ALLOWED = 1;
const int XmlFileSerializerException::FILE_NOT_FOUND = 2;
const int XmlFileSerializerException::END_OF_FILE = 3;

XmlFileSerializerException::XmlFileSerializerException() : Exception("NOT_ALLOWED"){
	code = NOT_ALLOWED;

	#ifdef DEBUG
	cout << "Constructeur par défault de XmlFileSerializerException" << endl;
	#endif
}

XmlFileSerializerException::XmlFileSerializerException(string message, int c) : Exception(message){
	code = c;

	#ifdef DEBUG
	cout << "Constructeur d'initialisation de XmlFileSerializerException" << endl;
	#endif
}

XmlFileSerializerException::XmlFileSerializerException(const XmlFileSerializerException& xE2) : Exception(xE2){
	code = xE2.code;

	#ifdef DEBUG
	cout << "Constructeur de copie de XmlFileSerializerException" << endl;
	#endif
}

XmlFileSerializerException::~XmlFileSerializerException(){
	#ifdef DEBUG
	cout << "destructeur de XmlFileSerializerException" << endl;
	#endif
}

int XmlFileSerializerException::getCode() const{
	return code;
}