#include<iostream>
#include<string>

using namespace std;

class Parcare {
private:
	string adresa;
	int nrLocuri;
	float tarifOra;
	int* oreOcupate;

public:
	Parcare() {
		this->adresa = "";
		this->nrLocuri = 0;
		this->tarifOra = 0;
		this->oreOcupate = nullptr;
	}

	Parcare(string adresa, int nrLocuri, int* oreOcupate) {
		this->adresa = adresa;
		this->tarifOra = 0;
		if (nrLocuri > 0 && oreOcupate != nullptr) {
			this->nrLocuri = nrLocuri;
			this->oreOcupate = new int[nrLocuri];
			for (int i = 0; i < nrLocuri; i++) {
				this->oreOcupate[i] = oreOcupate[i];
			}
		}
		else {
			this->nrLocuri = 0;
			this->oreOcupate = nullptr;
		}
	}

	Parcare(const Parcare& copie) {
		this->adresa = copie.adresa;
		this->nrLocuri = copie.nrLocuri;
		this->tarifOra = copie.tarifOra;
		if (copie.oreOcupate != nullptr) {
			this->oreOcupate = new int[copie.nrLocuri];
			for (int i = 0; i < copie.nrLocuri; i++) {
				this->oreOcupate[i] = copie.oreOcupate[i];
			}
		}
		else {
			this->oreOcupate = nullptr;
		}
	}

	Parcare& operator=(const Parcare& copie) {
		if (this != &copie) {
			if (this->oreOcupate != nullptr) {
				delete[] this->oreOcupate;
				this->oreOcupate = nullptr;
			}
			this->adresa = copie.adresa;
			this->nrLocuri = copie.nrLocuri;
			this->tarifOra = copie.tarifOra;
			if (copie.oreOcupate != nullptr) {
				this->oreOcupate = new int[copie.nrLocuri];
				for (int i = 0; i < copie.nrLocuri; i++) {
					this->oreOcupate[i] = copie.oreOcupate[i];
				}
			}
		}
		return *this;
	}

	~Parcare() {
		if (this->oreOcupate != nullptr) {
			delete[] this->oreOcupate;
		}
	}

	string getAdresa() const {
		return this->adresa;
	}

	void setAdresa(string adresaNoua) {
		if (adresaNoua.length() >= 2) {
			this->adresa = adresaNoua;
		}
		else {
			throw exception();
		}
	}

	float getTarifOra() const {
		return this->tarifOra;
	}

	void setTarifOra(float tarifNou) {
		if (tarifNou >= 0) {
			this->tarifOra = tarifNou;
		}
		else {
			throw exception();
		}
	}

	friend ostream& operator<<(ostream& out, const Parcare& p) {
		out << endl << "Adresa: " << p.adresa;
		out << endl << "Nr. locuri: " << p.nrLocuri;
		out << endl << "Tarif pe ora: " << p.tarifOra;
		out << endl << "Ore ocupate pe loc: ";
		for (int i = 0; i < p.nrLocuri; i++) {
			out << p.oreOcupate[i] << " ";
		}
		return out;
	}

	explicit operator float() const {
		return this->tarifOra;
	}

	float venitZilnic() {
		int totalOre = 0;
		for (int i = 0; i < this->nrLocuri; i++) {
			totalOre += this->oreOcupate[i];
		}
		return totalOre * this->tarifOra;
	}
};

class Mall {
private:
	string nume;
	Parcare parcare;

public:
	Mall(string nume, Parcare parcare) : nume(nume), parcare(parcare) {}

	float venitParcare() {
		return this->parcare.venitZilnic();
	}

	friend ostream& operator<<(ostream& out, const Mall& m) {
		out << endl << "Mall: " << m.nume;
		out << m.parcare;
		return out;
	}
};

int main() {
	Parcare p1;
	cout << p1;

	int ore[] = { 8, 3, 5, 10 };
	Parcare p2("Str. Doamnei 4", 4, ore);
	p2.setTarifOra(5);
	cout << p2;

	Parcare p3 = p2;
	cout << p3;

	p1 = p2;
	p1 = p1;
	cout << p1;

	cout << endl << "Adresa p2: " << p2.getAdresa();
	try {
		p2.setTarifOra(-2);
	}
	catch (...) {
		cout << endl << "Tarif invalid!";
	}

	cout << endl << "Conversie la float: " << (float)p2;
	cout << endl << "Venit zilnic p2: " << p2.venitZilnic();

	Mall m("AFI Cotroceni", p2);
	cout << endl << endl << "HAS-A:";
	cout << m;
	cout << endl << "Venit parcare mall: " << m.venitParcare();

	return 0;
}