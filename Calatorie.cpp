//#include<iostream>
//#include<cstring>
//
//using namespace std;
//
//class Calatorie {
//private:
//	const int id;
//	char* numeDestinatie;
//public:
//	static int nrCalatorii;
//
//	Calatorie(const char* numeDestinatie) :id(++nrCalatorii) {
//		if (numeDestinatie != nullptr && strlen(numeDestinatie) >= 2) {
//			this->numeDestinatie = new char[strlen(numeDestinatie) + 1];
//			strcpy_s(this->numeDestinatie, strlen(numeDestinatie) + 1, numeDestinatie);
//		}
//		else {
//			this->numeDestinatie = new char[strlen("Destinatie necunoscuta") + 1];
//			strcpy_s(this->numeDestinatie, strlen("Destinatie necunoscuta") + 1, "Destinatie necunoscuta");
//		}
//	}
//
//	Calatorie(const Calatorie& copie) :id(++nrCalatorii) {
//		if (copie.numeDestinatie != nullptr) {
//			this->numeDestinatie = new char[strlen(copie.numeDestinatie) + 1];
//			strcpy_s(this->numeDestinatie, strlen(copie.numeDestinatie) + 1, copie.numeDestinatie);
//		}
//		else {
//			this->numeDestinatie = nullptr;
//		}
//	}
//
//	void operator=(const Calatorie& copie) {
//		if (this->numeDestinatie != nullptr) {
//			delete[] this->numeDestinatie;
//			this->numeDestinatie = nullptr;
//		}
//
//		if (copie.numeDestinatie != nullptr) {
//			this->numeDestinatie = new char[strlen(copie.numeDestinatie) + 1];
//			strcpy_s(this->numeDestinatie, strlen(copie.numeDestinatie) + 1, copie.numeDestinatie);
//		}
//		else {
//			this->numeDestinatie = nullptr;
//		}
//	}
//
//	int getId() {
//		return this->id;
//	}
//
//	void setNumeDestinatie(const char* numeNou) {
//		if (numeNou != nullptr && strlen(numeNou) >= 2) {
//			if (this->numeDestinatie != nullptr) {
//				delete[] this->numeDestinatie;
//				this->numeDestinatie = nullptr;
//			}
//			this->numeDestinatie = new char[strlen(numeNou) + 1];
//			strcpy_s(this->numeDestinatie, strlen(numeNou) + 1, numeNou);
//		}
//		else {
//			throw exception();
//		}
//	}
//
//	void afisare() {
//		cout << endl << "Id calatorie: " << this->id;
//		cout << endl << "Destinatie: ";
//		if (this->numeDestinatie != nullptr) {
//			cout << this->numeDestinatie;
//		}
//		else {
//			cout << "-";
//		}
//	}
//
//	void operator()(const char* nouaDestinatie) {
//		this->setNumeDestinatie(nouaDestinatie);
//	}
//
//	~Calatorie() {
//		cout << endl << "S-a apelat destructorul!";
//		if (this->numeDestinatie != nullptr) {
//			delete[] this->numeDestinatie;
//		}
//	}
//};
//
//int Calatorie::nrCalatorii = 0;
//
//void main() {
//	Calatorie c1("Roma");
//	c1.afisare();
//
//	Calatorie c2("Paris");
//	c2.afisare();
//
//	cout << endl << "Id-ul calatoriei 2: " << c2.getId();
//
//	c1.setNumeDestinatie("Londra");
//	c1.afisare();
//
//	try {
//		c1.setNumeDestinatie("A");
//	}
//	catch (...) {
//		cout << endl << "Destinatie invalida!";
//	}
//
//	c1 = c2;
//	c1.afisare();
//
//	c2("Viena");
//	c2.afisare();
//	c1.afisare();
//
//	try {
//		c2("");
//	}
//	catch (...) {
//		cout << endl << "Destinatie invalida!";
//	}
//
//	Calatorie* c3 = new Calatorie("Barcelona");
//	c3->afisare();
//	delete c3;
//
//	cout << endl << "Numar calatorii: " << Calatorie::nrCalatorii;
//}