#include<iostream>
#include<cstring>

using namespace std;

class Comanda {
private:
	const int id;
	char* dataPlasare;
	float valoare;
	int nrProduse;
	bool livrata;
public:
	static int nrComenzi;

	Comanda() :id(++nrComenzi) {
		this->dataPlasare = new char[strlen("01.01.2026") + 1];
		strcpy_s(this->dataPlasare, strlen("01.01.2026") + 1, "01.01.2026");
		this->valoare = 0;
		this->nrProduse = 0;
		this->livrata = false;
	}

	Comanda(const char* dataPlasare, float valoare, int nrProduse, bool livrata) :id(++nrComenzi) {
		if (dataPlasare != nullptr && strlen(dataPlasare) == 10) {
			this->dataPlasare = new char[strlen(dataPlasare) + 1];
			strcpy_s(this->dataPlasare, strlen(dataPlasare) + 1, dataPlasare);
		}
		else {
			this->dataPlasare = new char[strlen("01.01.2026") + 1];
			strcpy_s(this->dataPlasare, strlen("01.01.2026") + 1, "01.01.2026");
		}

		if (valoare >= 0) {
			this->valoare = valoare;
		}
		else {
			this->valoare = 0;
		}

		if (nrProduse >= 0) {
			this->nrProduse = nrProduse;
		}
		else {
			this->nrProduse = 0;
		}

		this->livrata = livrata;
	}

	Comanda(const Comanda& copie) :id(++nrComenzi) {
		if (copie.dataPlasare != nullptr) {
			this->dataPlasare = new char[strlen(copie.dataPlasare) + 1];
			strcpy_s(this->dataPlasare, strlen(copie.dataPlasare) + 1, copie.dataPlasare);
		}
		else {
			this->dataPlasare = nullptr;
		}
		this->valoare = copie.valoare;
		this->nrProduse = copie.nrProduse;
		this->livrata = copie.livrata;
	}

	Comanda& operator=(const Comanda& copie) {
		if (this != &copie) {
			if (this->dataPlasare != nullptr) {
				delete[] this->dataPlasare;
				this->dataPlasare = nullptr;
			}

			if (copie.dataPlasare != nullptr) {
				this->dataPlasare = new char[strlen(copie.dataPlasare) + 1];
				strcpy_s(this->dataPlasare, strlen(copie.dataPlasare) + 1, copie.dataPlasare);
			}
			this->valoare = copie.valoare;
			this->nrProduse = copie.nrProduse;
			this->livrata = copie.livrata;
		}
		return *this;
	}

	float getValoare() {
		return this->valoare;
	}

	void setValoare(float valoareNoua) {
		if (valoareNoua >= 0) {
			this->valoare = valoareNoua;
		}
		else {
			throw exception();
		}
	}

	int getNrProduse() {
		return this->nrProduse;
	}

	void setNrProduse(int nrProduseNou) {
		if (nrProduseNou >= 0) {
			this->nrProduse = nrProduseNou;
		}
		else {
			throw exception();
		}
	}

	bool getLivrata() {
		return this->livrata;
	}

	void setLivrata(bool livrataNou) {
		this->livrata = livrataNou;
	}

	void afisare() {
		cout << endl << "Id: " << this->id;
		cout << endl << "Data plasare: " << this->dataPlasare;
		cout << endl << "Valoare: " << this->valoare << " lei";
		cout << endl << "Nr. produse: " << this->nrProduse;
		cout << endl << "Livrata: ";
		if (this->livrata) {
			cout << "da";
		}
		else {
			cout << "nu";
		}
	}

	~Comanda() {
		cout << endl << "S-a apelat destructorul!";
		if (this->dataPlasare != nullptr) {
			delete[] this->dataPlasare;
		}
	}
};

int Comanda::nrComenzi = 0;

void main() {
	Comanda c1;
	c1.afisare();

	Comanda c2("15.11.2026", 349.99, 3, true);
	c2.afisare();

	Comanda c3("ieri", -20, -1, false);
	c3.afisare();

	Comanda* c4 = new Comanda("20.11.2026", 120, 2, false);
	c4->afisare();
	delete c4;

	Comanda c5 = c2;
	c5.afisare();

	cout << endl << "Valoare: " << c5.getValoare();
	c5.setValoare(400);
	try {
		c5.setValoare(-10);
	}
	catch (...) {
		cout << endl << "Valoare invalida!";
	}

	cout << endl << "Nr. produse: " << c5.getNrProduse();
	c5.setNrProduse(5);
	try {
		c5.setNrProduse(-2);
	}
	catch (...) {
		cout << endl << "Nr. produse invalid!";
	}

	cout << endl << "Livrata: " << c5.getLivrata();
	c5.setLivrata(false);

	c5.afisare();

	c1 = c2;
	c1.afisare();

	c1 = c1;
	c1.afisare();

	cout << endl << "Numar comenzi: " << Comanda::nrComenzi;
}