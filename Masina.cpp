#include<iostream>
#include<cstring>

using namespace std;

class Masina {
private:
	char* marca;
	int anFabricatie;
	float putereMotor;
	int nrUsi;
	int kilometraj;
public:
	Masina() {
		this->marca = new char[strlen("Marca necunoscuta") + 1];
		strcpy_s(this->marca, strlen("Marca necunoscuta") + 1, "Marca necunoscuta");
		this->anFabricatie = 0;
		this->putereMotor = 0;
		this->nrUsi = 4;
		this->kilometraj = 0;
	}

	Masina(const char* marca, int anFabricatie, float putereMotor, int nrUsi, int kilometraj) {
		if (marca != nullptr && strlen(marca) >= 2) {
			this->marca = new char[strlen(marca) + 1];
			strcpy_s(this->marca, strlen(marca) + 1, marca);
		}
		else {
			this->marca = new char[strlen("Marca necunoscuta") + 1];
			strcpy_s(this->marca, strlen("Marca necunoscuta") + 1, "Marca necunoscuta");
		}

		if (anFabricatie >= 1886 && anFabricatie <= 2026) {
			this->anFabricatie = anFabricatie;
		}
		else {
			this->anFabricatie = 0;
		}

		if (putereMotor > 0) {
			this->putereMotor = putereMotor;
		}
		else {
			this->putereMotor = 0;
		}

		if (nrUsi >= 2 && nrUsi <= 5) {
			this->nrUsi = nrUsi;
		}
		else {
			this->nrUsi = 4;
		}

		if (kilometraj >= 0) {
			this->kilometraj = kilometraj;
		}
		else {
			this->kilometraj = 0;
		}
	}

	Masina(const Masina& copie) {
		if (copie.marca != nullptr) {
			this->marca = new char[strlen(copie.marca) + 1];
			strcpy_s(this->marca, strlen(copie.marca) + 1, copie.marca);
		}
		else {
			this->marca = nullptr;
		}
		this->anFabricatie = copie.anFabricatie;
		this->putereMotor = copie.putereMotor;
		this->nrUsi = copie.nrUsi;
		this->kilometraj = copie.kilometraj;
	}

	Masina& operator=(const Masina& copie) {
		if (this != &copie) {
			if (this->marca != nullptr) {
				delete[] this->marca;
				this->marca = nullptr;
			}

			if (copie.marca != nullptr) {
				this->marca = new char[strlen(copie.marca) + 1];
				strcpy_s(this->marca, strlen(copie.marca) + 1, copie.marca);
			}
			this->anFabricatie = copie.anFabricatie;
			this->putereMotor = copie.putereMotor;
			this->nrUsi = copie.nrUsi;
			this->kilometraj = copie.kilometraj;
		}
		return *this;
	}

	float getPutereMotor() {
		return this->putereMotor;
	}

	void setPutereMotor(float putereMotorNou) {
		if (putereMotorNou > 0) {
			this->putereMotor = putereMotorNou;
		}
		else {
			throw exception();
		}
	}

	int getNrUsi() {
		return this->nrUsi;
	}

	void setNrUsi(int nrUsiNou) {
		if (nrUsiNou >= 2 && nrUsiNou <= 5) {
			this->nrUsi = nrUsiNou;
		}
		else {
			throw exception();
		}
	}

	int getKilometraj() {
		return this->kilometraj;
	}

	void setKilometraj(int kilometrajNou) {
		if (kilometrajNou >= 0) {
			this->kilometraj = kilometrajNou;
		}
		else {
			throw exception();
		}
	}

	void afisare() {
		cout << endl << "Marca: " << this->marca;
		cout << endl << "An fabricatie: " << this->anFabricatie;
		cout << endl << "Putere motor: " << this->putereMotor << " CP";
		cout << endl << "Nr. usi: " << this->nrUsi;
		cout << endl << "Kilometraj: " << this->kilometraj << " km";
	}

	~Masina() {
		cout << endl << "S-a apelat destructorul!";
		if (this->marca != nullptr) {
			delete[] this->marca;
		}
	}
};

void main() {
	Masina m1;
	m1.afisare();

	Masina m2("Dacia", 2021, 90.5, 5, 45000);
	m2.afisare();

	Masina m3("", 1700, -100, 9, -20);
	m3.afisare();

	Masina* m4 = new Masina("Toyota", 2018, 122, 4, 98000);
	m4->afisare();
	delete m4;

	Masina m5 = m2;
	m5.afisare();

	cout << endl << "Putere motor: " << m5.getPutereMotor();
	m5.setPutereMotor(110);
	try {
		m5.setPutereMotor(-5);
	}
	catch (...) {
		cout << endl << "Putere motor invalida!";
	}

	cout << endl << "Nr. usi: " << m5.getNrUsi();
	m5.setNrUsi(3);
	try {
		m5.setNrUsi(7);
	}
	catch (...) {
		cout << endl << "Nr. usi invalid!";
	}

	cout << endl << "Kilometraj: " << m5.getKilometraj();
	m5.setKilometraj(50000);
	try {
		m5.setKilometraj(-1);
	}
	catch (...) {
		cout << endl << "Kilometraj invalid!";
	}

	m5.afisare();

	m1 = m2;
	m1.afisare();

	m1 = m1;
	m1.afisare();
}