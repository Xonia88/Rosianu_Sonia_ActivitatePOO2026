#include<iostream>
#include<cstring>

using namespace std;

class Magazin {
private:
	const int id;
	char* denumire;
	int nrProduse;
	float* preturi;
	int* stocuri;
public:
	static int nrMagazine;

	Magazin() :id(++nrMagazine) {
		this->denumire = new char[strlen("Magazin necunoscut") + 1];
		strcpy_s(this->denumire, strlen("Magazin necunoscut") + 1, "Magazin necunoscut");
		this->nrProduse = 0;
		this->preturi = nullptr;
		this->stocuri = nullptr;
	}

	Magazin(const char* denumire, int nrProduse, float* preturi, int* stocuri) :id(++nrMagazine) {
		this->denumire = new char[strlen(denumire) + 1];
		strcpy_s(this->denumire, strlen(denumire) + 1, denumire);

		if (nrProduse > 0 && preturi != nullptr && stocuri != nullptr) {
			this->nrProduse = nrProduse;
			this->preturi = new float[nrProduse];
			this->stocuri = new int[nrProduse];
			for (int i = 0; i < nrProduse; i++) {
				this->preturi[i] = preturi[i];
				this->stocuri[i] = stocuri[i];
			}
		}
		else {
			this->nrProduse = 0;
			this->preturi = nullptr;
			this->stocuri = nullptr;
		}
	}

	Magazin(const Magazin& copie) :id(++nrMagazine) {
		this->denumire = new char[strlen(copie.denumire) + 1];
		strcpy_s(this->denumire, strlen(copie.denumire) + 1, copie.denumire);

		this->nrProduse = copie.nrProduse;
		if (copie.preturi != nullptr && copie.stocuri != nullptr) {
			this->preturi = new float[copie.nrProduse];
			this->stocuri = new int[copie.nrProduse];
			for (int i = 0; i < copie.nrProduse; i++) {
				this->preturi[i] = copie.preturi[i];
				this->stocuri[i] = copie.stocuri[i];
			}
		}
		else {
			this->preturi = nullptr;
			this->stocuri = nullptr;
		}
	}

	Magazin& operator=(const Magazin& copie) {
		if (this != &copie) {
			if (this->denumire != nullptr) {
				delete[] this->denumire;
				this->denumire = nullptr;
			}
			if (this->preturi != nullptr) {
				delete[] this->preturi;
				this->preturi = nullptr;
			}
			if (this->stocuri != nullptr) {
				delete[] this->stocuri;
				this->stocuri = nullptr;
			}

			this->denumire = new char[strlen(copie.denumire) + 1];
			strcpy_s(this->denumire, strlen(copie.denumire) + 1, copie.denumire);

			this->nrProduse = copie.nrProduse;
			if (copie.preturi != nullptr && copie.stocuri != nullptr) {
				this->preturi = new float[copie.nrProduse];
				this->stocuri = new int[copie.nrProduse];
				for (int i = 0; i < copie.nrProduse; i++) {
					this->preturi[i] = copie.preturi[i];
					this->stocuri[i] = copie.stocuri[i];
				}
			}
			else {
				this->preturi = nullptr;
				this->stocuri = nullptr;
			}
		}
		return *this;
	}

	int getId() {
		return this->id;
	}

	int getNrProduse() {
		return this->nrProduse;
	}

	int* getStocuri() {
		if (this->stocuri == nullptr) {
			return nullptr;
		}
		int* copie = new int[this->nrProduse];
		for (int i = 0; i < this->nrProduse; i++) {
			copie[i] = this->stocuri[i];
		}
		return copie;
	}

	void setPreturi(float* preturiNoi, int nrProduseNou) {
		if (preturiNoi != nullptr && nrProduseNou == this->nrProduse && nrProduseNou > 0) {
			if (this->preturi != nullptr) {
				delete[] this->preturi;
				this->preturi = nullptr;
			}
			this->preturi = new float[nrProduseNou];
			for (int i = 0; i < nrProduseNou; i++) {
				this->preturi[i] = preturiNoi[i];
			}
		}
		else {
			throw exception();
		}
	}

	void setDenumire(const char* denumireNoua) {
		if (denumireNoua != nullptr && strlen(denumireNoua) >= 3) {
			if (this->denumire != nullptr) {
				delete[] this->denumire;
				this->denumire = nullptr;
			}
			this->denumire = new char[strlen(denumireNoua) + 1];
			strcpy_s(this->denumire, strlen(denumireNoua) + 1, denumireNoua);
		}
		else {
			throw exception();
		}
	}

	void afisare() {
		cout << endl << "Id: " << this->id;
		cout << endl << "Denumire: " << this->denumire;
		cout << endl << "Nr. produse: " << this->nrProduse;
		for (int i = 0; i < this->nrProduse; i++) {
			cout << endl << "  Produs " << i + 1 << ": " << this->preturi[i] << " lei, stoc " << this->stocuri[i];
		}
	}

	~Magazin() {
		cout << endl << "S-a apelat destructorul!";
		if (this->denumire != nullptr) {
			delete[] this->denumire;
		}
		if (this->preturi != nullptr) {
			delete[] this->preturi;
		}
		if (this->stocuri != nullptr) {
			delete[] this->stocuri;
		}
	}
};

int Magazin::nrMagazine = 0;

void main() {
	Magazin m1;
	m1.afisare();

	float preturi[] = { 4.5, 12, 7.25 };
	int stocuri[] = { 100, 20, 55 };
	Magazin m2("Mega Image", 3, preturi, stocuri);
	m2.afisare();

	Magazin m3 = m2;
	m3.afisare();

	m1 = m2;
	m1.afisare();

	cout << endl << "Id-ul lui m2: " << m2.getId();

	int* vStocuri = m2.getStocuri();
	cout << endl << "Stocuri din getter: ";
	for (int i = 0; i < m2.getNrProduse(); i++) {
		cout << vStocuri[i] << " ";
	}
	delete[] vStocuri;

	float preturiNoi[] = { 5, 13.5, 8 };
	m2.setPreturi(preturiNoi, 3);
	m2.setDenumire("Mega Image Unirii");
	m2.afisare();

	try {
		m2.setPreturi(preturiNoi, 5);
	}
	catch (...) {
		cout << endl << "Preturi invalide!";
	}

	try {
		m2.setDenumire("AB");
	}
	catch (...) {
		cout << endl << "Denumire invalida!";
	}

	m1.afisare();

	m1 = m1;
	m1.afisare();

	cout << endl << "Numar magazine: " << Magazin::nrMagazine;
}