#include "Timing.h"
#include <iostream>
#include <cstring>
#include <sstream>
using namespace std;

int jourVersIndex(string jour);

namespace planning{

	const string Timing::MONDAY = "Lundi";
	const string Timing::TUESDAY = "Mardi";
	const string Timing::WEDNESDAY = "Mercredi";
	const string Timing::THURSDAY = "Jeudi";
	const string Timing::FRIDAY = "Vendredi";
	const string Timing::SATURDAY = "Samedi";
	const string Timing::SUNDAY = "Dimanche";

	istream& operator>>(istream& is, Timing& t){
		string isDay, tag;
		getline(is, tag);
		getline(is, tag);
		getline(is, isDay);
		getline(is, tag);
		getline(is, tag);
		is >> t.start;
		getline(is, tag);
		getline(is, tag);
		is >> t.duration;
		getline(is, tag);
		getline(is, tag);

		t.setDay(isDay);

		return is;
	}

	ostream& operator<<(ostream& os, const Timing& t){
		os << "<Timing>" << endl;
		os << "<day>" << endl;
		os << t.day << endl;
		os << "</day>" << endl;
		os << "<start>" << endl;
		os << t.start << endl;
		os << "</start>" << endl;
		os << "<duration>" << endl;
		os << t.duration << endl;
		os << "</duration>" << endl;
		os << "</Timing>";

		return os;
	}

	int Timing::dayToIndex(string day)
	{
		if (day == MONDAY) 	return 0;
		if (day == TUESDAY) 	return 1;
		if (day == WEDNESDAY) 	return 2;
		if (day == THURSDAY) 	return 3;
		if (day == FRIDAY) 	return 4;
		if (day == SATURDAY) 	return 5;
		if (day == SUNDAY) 	return 6;
		return -1;
	}

	Timing::Timing(){
		day = "Lundi";

		#ifdef DEBUG
		cout << "--- constructeur par default Timing ---" << endl;
		#endif
	}

	Timing::Timing(string t, Time a, Time b){
		//day = t;
		setDay(t);
		start = a;
		duration = b;

		start + duration;


		#ifdef DEBUG
		cout << "--- Constructeur d'initialisation Timing ---" << endl;
		#endif
	}

	Timing::Timing(const Timing& Timing2){
		day = Timing2.day;
		start = Timing2.start;
		duration = Timing2.duration;

		#ifdef DEBUG
		cout << "--- Constructeur de copie Timing ---" << endl;
		#endif
	}

	Timing::~Timing(){
		#ifdef DEBUG
		cout << "--- Destructeur de Timing ---" << endl;
		#endif
	}

	void Timing::setDay(string t){
		if(t == MONDAY || t == TUESDAY || t == WEDNESDAY || t == THURSDAY || t == FRIDAY || t == SATURDAY || t == SUNDAY){
	        day = t;
	    }
	    else
	    	throw TimingException("Jour invalide", TimingException::INVALID_DAY);
	}

	void Timing::setStart(const Time& a){
		start = a;
	}

	void Timing::setDuration(const Time& a){
		if(a.getHour() + a.getMinute() <= 0) return;
		duration = a;
	}

	const string& Timing::getDay() const{
		return day;
	}

	Time Timing::getStart() const{
		return start;
	}

	Time Timing::getDuration() const{
		return duration;
	}

	void Timing::display(ostream& os) const{
		os << endl;
		os << "Jour : " << day << endl;
		os << "Start : ";
		start.display(os);
		os << "Duration : ";
		duration.display(os);
	}

	std::string Timing::toString() const {
	    std::stringstream ss;

	    ss << day << " : " << start.toString()
	       << " (durée : " << duration.toString() << ")";

	    return ss.str();
	}

	bool Timing::operator<(const Timing& t) const
	{
		int indexDay1 = dayToIndex(day);
    	int indexDay2 = dayToIndex(t.day);

    	if (indexDay1 < indexDay2) return true;
    	if (indexDay1 > indexDay2) return false;

    	if (start < t.start) return true;
    	if (start > t.start) return false;

    	if (duration < t.duration) return true;
    	if (duration > t.duration) return false;

    	return false;
	}

	bool Timing::operator>(const Timing& t) const
	{
    	return t < (*this);
	}

	bool Timing::operator==(const Timing& t) const
	{
		return (dayToIndex(day) == dayToIndex(t.day) &&
				(start == t.start) &&
				(duration == t.duration));
	}


	bool Timing::intersect(const Timing& t) const{
		if(day != t.day)
			return false;

		Time end1 = start + duration;
		Time end2 = t.start + t.duration;

		if(start < end2 && t.start < end1)
			return true;

		return false;
	}
}

