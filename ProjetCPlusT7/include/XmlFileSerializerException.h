#ifndef XMLFILESERIALIZEREXCEPTION_H
#define XMLFILESERIALIZEREXCEPTION_H
using namespace std;
#include "Exception.h"

class XmlFileSerializerException : public Exception{
private:
	int code;

public:
	static const int NOT_ALLOWED;
	static const int FILE_NOT_FOUND;
	static const int END_OF_FILE;

	XmlFileSerializerException();
	XmlFileSerializerException(string message, int c);
	XmlFileSerializerException(const XmlFileSerializerException& xE2);
	~XmlFileSerializerException();

	int getCode() const;
};



#endif