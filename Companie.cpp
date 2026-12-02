#include<iostream>
#include<cstring>

using namespace std;

class Companie {
private:
	const int id;
	char* nume;
	float cifraAfaceri;
public:
	static int nrCompanii;

	Companie() :id(++nrCompanii) {
		this->nume = new char[strlen("Companie necunoscuta") + 1];
		strcpy_s(this->nume, strlen("Companie necunoscuta") + 1, "Companie necunoscuta");
		this->cifraAfaceri = 0;
	}

	Companie(const char* nume) :id(++nrCompanii) {
		if (nume != nullptr && strlen(nume) >= 2) {
			this->nume = new char[strlen(nume) + 1];
			strcpy_s(this->nume, strlen(nume) + 1, nume);
		}
		else {
			this->nume = new char[strlen("Companie necunoscuta") + 1];
			strcpy_s(this->nume, strlen("Companie necunoscuta") + 1, "Companie necunoscuta");
		}
		this->cifraAfaceri = 0;
	}

	Companie(const Companie& copie) :id(++nrCompanii) {
		if (copie.nume != nullptr) {
			this->nume = new char[strlen(copie.nume) + 1];
			strcpy_s(this->nume, strlen(copie.nume) + 1, copie.nume);
		}
		else {
			this->nume = nullptr;
		}
		this->cifraAfaceri = copie.cifraAfaceri;
	}

	void operator=(const Companie& copie) {
		if (this->nume != nullptr) {
			delete[] this->nume;
			this->nume = nullptr;
		}

		if (copie.nume != nullptr) {
			this->nume = new char[strlen(copie.nume) + 1];
			strcpy_s(this->nume, strlen(copie.nume) + 1, copie.nume);
		}
		else {
			this->nume = nullptr;
		}

		this->cifraAfaceri = copie.cifraAfaceri;
	}

	int getId() {
		return this->id;
	}

	void setNume(const char* numeNou) {
		if (numeNou != nullptr && strlen(numeNou) >= 2) {
			if (this->nume != nullptr) {
				delete[] this->nume;
				this->nume = nullptr;
			}
			this->nume = new char[strlen(numeNou) + 1];
			strcpy_s(this->nume, strlen(numeNou) + 1, numeNou);
		}
		else {
			throw exception();
		}
	}

	void afisare() {
		cout << endl << "Id: " << this->id;
		cout << endl << "Nume: ";
		if (this->nume != nullptr) {
			cout << this->nume;
		}
		else {
			cout << "-";
		}
		cout << endl << "Cifra de afaceri: " << this->cifraAfaceri << " lei";
	}

	~Companie() {
		cout << endl << "S-a apelat destructorul!";
		if (this->nume != nullptr) {
			delete[] this->nume;
		}
	}
};

int Companie::nrCompanii = 0;

void main() {
	Companie c1;
	c1.afisare();

	Companie c2("Bitdefender");
	c2.afisare();

	cout << endl << "Id-ul companiei 2: " << c2.getId();

	c1.setNume("Orange Romania");
	c1.afisare();

	try {
		c1.setNume("A");
	}
	catch (...) {
		cout << endl << "Nume invalid!";
	}

	c1 = c2;
	c1.afisare();

	c2.setNume("Bitdefender Romania");
	c2.afisare();
	c1.afisare();

	Companie* c3 = new Companie("UiPath");
	c3->afisare();
	delete c3;

	cout << endl << "Numar companii: " << Companie::nrCompanii;
}