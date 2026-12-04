#include<iostream>
#include<cstring>

using namespace std;

class Animal {
private:
	char* nume;
	int varsta;
	float greutate;
	char* specie;
	bool vaccinat;
public:
	Animal() {
		this->nume = new char[strlen("Fara nume") + 1];
		strcpy_s(this->nume, strlen("Fara nume") + 1, "Fara nume");
		this->varsta = 0;
		this->greutate = 0;
		this->specie = new char[strlen("Necunoscuta") + 1];
		strcpy_s(this->specie, strlen("Necunoscuta") + 1, "Necunoscuta");
		this->vaccinat = false;
	}

	Animal(const char* nume, int varsta, float greutate, const char* specie, bool vaccinat) {
		if (nume != nullptr && strlen(nume) >= 2) {
			this->nume = new char[strlen(nume) + 1];
			strcpy_s(this->nume, strlen(nume) + 1, nume);
		}
		else {
			this->nume = new char[strlen("Fara nume") + 1];
			strcpy_s(this->nume, strlen("Fara nume") + 1, "Fara nume");
		}

		if (varsta >= 0 && varsta <= 100) {
			this->varsta = varsta;
		}
		else {
			this->varsta = 0;
		}

		if (greutate > 0) {
			this->greutate = greutate;
		}
		else {
			this->greutate = 0;
		}

		if (specie != nullptr && strlen(specie) >= 2) {
			this->specie = new char[strlen(specie) + 1];
			strcpy_s(this->specie, strlen(specie) + 1, specie);
		}
		else {
			this->specie = new char[strlen("Necunoscuta") + 1];
			strcpy_s(this->specie, strlen("Necunoscuta") + 1, "Necunoscuta");
		}

		this->vaccinat = vaccinat;
	}

	Animal(const Animal& copie) {
		if (copie.nume != nullptr) {
			this->nume = new char[strlen(copie.nume) + 1];
			strcpy_s(this->nume, strlen(copie.nume) + 1, copie.nume);
		}
		else {
			this->nume = nullptr;
		}
		if (copie.specie != nullptr) {
			this->specie = new char[strlen(copie.specie) + 1];
			strcpy_s(this->specie, strlen(copie.specie) + 1, copie.specie);
		}
		else {
			this->specie = nullptr;
		}
		this->varsta = copie.varsta;
		this->greutate = copie.greutate;
		this->vaccinat = copie.vaccinat;
	}

	Animal& operator=(const Animal& copie) {
		if (this != &copie) {
			if (this->nume != nullptr) {
				delete[] this->nume;
				this->nume = nullptr;
			}
			if (this->specie != nullptr) {
				delete[] this->specie;
				this->specie = nullptr;
			}

			if (copie.nume != nullptr) {
				this->nume = new char[strlen(copie.nume) + 1];
				strcpy_s(this->nume, strlen(copie.nume) + 1, copie.nume);
			}
			if (copie.specie != nullptr) {
				this->specie = new char[strlen(copie.specie) + 1];
				strcpy_s(this->specie, strlen(copie.specie) + 1, copie.specie);
			}
			this->varsta = copie.varsta;
			this->greutate = copie.greutate;
			this->vaccinat = copie.vaccinat;
		}
		return *this;
	}

	float getGreutate() {
		return this->greutate;
	}

	void setGreutate(float greutateNoua) {
		if (greutateNoua > 0) {
			this->greutate = greutateNoua;
		}
		else {
			throw exception();
		}
	}

	char* getSpecie() {
		char* copie = new char[strlen(this->specie) + 1];
		strcpy_s(copie, strlen(this->specie) + 1, this->specie);
		return copie;
	}

	void setSpecie(const char* specieNoua) {
		if (specieNoua != nullptr && strlen(specieNoua) >= 2) {
			if (this->specie != nullptr) {
				delete[] this->specie;
				this->specie = nullptr;
			}
			this->specie = new char[strlen(specieNoua) + 1];
			strcpy_s(this->specie, strlen(specieNoua) + 1, specieNoua);
		}
		else {
			throw exception();
		}
	}

	bool getVaccinat() {
		return this->vaccinat;
	}

	void setVaccinat(bool vaccinatNou) {
		this->vaccinat = vaccinatNou;
	}

	void afisare() {
		cout << endl << "Nume: " << this->nume;
		cout << endl << "Varsta: " << this->varsta << " ani";
		cout << endl << "Greutate: " << this->greutate << " kg";
		cout << endl << "Specie: " << this->specie;
		cout << endl << "Vaccinat: ";
		if (this->vaccinat) {
			cout << "da";
		}
		else {
			cout << "nu";
		}
	}

	~Animal() {
		cout << endl << "S-a apelat destructorul!";
		if (this->nume != nullptr) {
			delete[] this->nume;
		}
		if (this->specie != nullptr) {
			delete[] this->specie;
		}
	}
};

void main() {
	Animal a1;
	a1.afisare();

	Animal a2("Rex", 4, 28.5, "Caine", true);
	a2.afisare();

	Animal a3("X", -2, -5, "", false);
	a3.afisare();

	Animal* a4 = new Animal("Tom", 2, 4.2, "Pisica", true);
	a4->afisare();
	delete a4;

	Animal a5 = a2;
	a5.afisare();

	cout << endl << "Greutate: " << a5.getGreutate();
	a5.setGreutate(30);
	try {
		a5.setGreutate(-2);
	}
	catch (...) {
		cout << endl << "Greutate invalida!";
	}

	char* specie = a5.getSpecie();
	cout << endl << "Specie: " << specie;
	delete[] specie;
	a5.setSpecie("Lup");
	try {
		a5.setSpecie("");
	}
	catch (...) {
		cout << endl << "Specie invalida!";
	}

	cout << endl << "Vaccinat: " << a5.getVaccinat();
	a5.setVaccinat(false);

	a5.afisare();

	a1 = a2;
	a1.afisare();

	a1 = a1;
	a1.afisare();
}