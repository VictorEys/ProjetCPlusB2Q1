#include<iostream>
#include<sstream>
#include<string>

#include "Time.h"

using namespace std;

namespace planning{

	Time operator+(int minute, const Time& t)
	{
		return t + minute;
	}

	Time operator-(int minute, const Time& t)
	{
		int totMinutes = t.hour * 60 + t.minute;
		totMinutes = minute - totMinutes;

		if(totMinutes < 0)
			throw TimeException("Heure ne peut pas être plus petit que 0", TimeException::OVERFLOW);

		return Time(totMinutes);
	}

	istream& operator>>(istream& is, Time& t)
	{
		/*string saisie;
		is >> saisie;

		for(int i = 0; i < saisie.length(); i++)
		{
			if(saisie[i] == 'h' || saisie[i] == 'H')
				saisie[i] = ' ';
		}

		stringstream ss(saisie);
		int h, m;
		ss >> h >> m;

		t.hour = h;
		t.minute = m;

		return is;*/

		string isHour, isMinute, tag;
		getline(is, tag);
		getline(is, tag);
		getline(is, isHour);
		getline(is, tag);
		getline(is, tag);
		getline(is, isMinute);
		getline(is, tag);
		getline(is, tag);

		t.setHour(stoi(isHour));
		t.setMinute(stoi(isMinute));

		return is;
	}

	ostream& operator<<(ostream& os, const Time& t)
	{
		/*stringstream ss;

		ss << t.hour << "h" << t.minute;

		os << ss.str();*/

		/*t.display(os);

		return os;*/

		os << "<Time>" << endl;
		os << "<hour>" << endl;
		os << t.hour << endl;
		os << "</hour>" << endl;
		os << "<minute>" << endl;
		os << t.minute << endl;
		os << "</minute>" << endl;
		os << "</Time>";

		return os;
	}

	Time::Time(){
		hour = 0;
		minute = 0;

		#ifdef DEBUG
		cout << "--- Constructeur par défaut Time ---" << endl;
		#endif
	}

	Time::Time(int c, int d){
		if(c < 0 || c > 23)
			throw TimeException("Heure invalide : heure doit être entre 0 et 23", TimeException::INVALID_HOUR);

		if(d < 0 || d >= 60)
			throw TimeException("Minute invalide : minute doit être entre 0 et 59 !", TimeException::INVALID_MINUTE);

		hour = c;
		minute = d;

		#ifdef DEBUG
		cout << "--- Constructeur d'initialisation Time ---" << endl;
		#endif
	}

	Time::Time(int c){
		if(c < 0)
			throw TimeException("Durée en minutes ne peut pas être négative !", TimeException::INVALID_MINUTE);

		hour = c / 60;
		minute = c % 60;

		#ifdef DEBUG
		cout << "--- Constructeur avec seulement minutes ---" << endl;
		#endif
	}

	Time::Time(const Time& Time2){
		hour = Time2.hour;
		minute = Time2.minute;

		#ifdef DEBUG
		cout << "--- Constructeur de copie Time ---" << endl;
		#endif
	}

	Time::~Time(){
		#ifdef DEBUG
		cout << "--- Destructeur de Time ---" << endl;
		#endif
	}

	void Time::setHour(int c){
		if(c < 0 || c > 23)
			throw TimeException("Heure invalide : heure doit être entre 0 et 23", TimeException::INVALID_HOUR);
		hour = c;
	}

	void Time::setMinute(int c){
		if(c < 0 || c > 59)
			throw TimeException("Minute invalide : minute doit être entre 0 et 59 !", TimeException::INVALID_MINUTE);
		minute = c;
	}

	int Time::getHour() const{
		return hour;
	}

	int Time::getMinute() const{
		return minute;
	}

	void Time::display(ostream& os) const{
		if(hour < 10) os << "0";
		os << hour << "h";

		if(minute < 10) os << "0";
		os << minute << endl;
	}

	Time& Time::operator=(const Time& t)
	{
		hour = t.hour;
		minute = t.minute;

		return (*this);
	}

	Time Time::operator+(int t) const
	{
		Time resultat;

		resultat = (*this);
		
		resultat.minute += t;

		resultat.hour = resultat.hour  + resultat.minute / 60;
		resultat.minute = resultat.minute % 60;

		if(resultat.hour > 23)
			throw TimeException("Heure ne peut pas être plus grand que 23", TimeException::OVERFLOW);
		return resultat;
	}

	Time Time::operator+(const Time& t)
	{
		Time resultat;

		resultat.minute = (hour * 60 + minute) + (t.hour * 60 + t.minute);

		resultat.hour = resultat.minute / 60;
		resultat.minute = resultat.minute % 60;

		if(resultat.hour > 23)
			throw TimeException("Heure ne peut pas être plus grand que 23", TimeException::OVERFLOW);


		return resultat;
	}

	Time Time::operator-(int t) const
	{
		Time resultat;
		int totMinutes;

		totMinutes = hour * 60 + minute;
		totMinutes -= t;

		if(totMinutes < 0)
			throw TimeException("Heure ne peut pas être plus petit que 0", TimeException::OVERFLOW);

		resultat.hour = totMinutes / 60;
		resultat.minute = totMinutes % 60;
		
		return resultat;		 
	}

	Time Time::operator-(const Time& t)
	{
		Time resultat;
		int totMinutes = (hour * 60 + minute) - (t.hour * 60 + t.minute);

		if(totMinutes < 0)
			if(totMinutes < 0)
			throw TimeException("Heure ne peut pas être plus petit que 0", TimeException::OVERFLOW);

		resultat.hour = totMinutes / 60;
		resultat.minute = totMinutes % 60;

		return resultat;
	}

	bool Time::operator<(const Time& t) const
	{
		int totMinutes1 = hour * 60 + minute;
		int totMinutes2 = t.hour * 60 + t.minute;

		if(totMinutes1 < totMinutes2)
			return true;

		return false;
	}

	bool Time::operator>(const Time& t) const
	{
		return t < *this;
	}

	bool Time::operator==(const Time& t) const
	{
		int totMinutes1 = hour * 60 + minute;
		int totMinutes2 = t.hour * 60 + t.minute;

		if(totMinutes1 == totMinutes2)
			return true;

		return false;
	}

	Time& Time::operator++() 
	{
		*this = (*this) + 30;
		return *this;
	}

	Time Time::operator++(int)
	{
		Time tmp(*this);
		
		*this = (*this) + 30;

		return tmp;
	}

	Time& Time::operator--()
	{
		*this = (*this) - 30;
		return *this;
	}

	Time Time::operator--(int)
	{
		Time tmp(*this);
		
		*this = (*this) - 30;

		return tmp;
	}
}