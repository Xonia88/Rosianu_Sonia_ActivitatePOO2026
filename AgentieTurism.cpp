#include<iostream>
#include<string>

using namespace std;

class AgentieTurism {
private:
	string denumire;
	int nrExcursii;
	float incasariTotale;
	int* nrTuristi;

public:
	AgentieTurism() {
		this->denumire = "";
		this->nrExcursii = 0;
		this->incasariTotale = 0;
		this->nrTuristi = nullptr;
	}

	AgentieTurism(string denumire, int nrExcursii, int* nrTuristi) {
		this->denumire = denumire;
		this->incasariTotale = 0;
		if (nrExcursii > 0 && nrTuristi != nullptr) {
			this->nrExcursii = nrExcursii;
			this->nrTuristi = new int[nrExcursii];
			for (int i = 0; i < nrExcursii; i++) {
				this->nrTuristi[i] = nrTuristi[i];
			}
		}
		else {
			this->nrExcursii = 0;
			this->nrTuristi = nullptr;
		}
	}

	AgentieTurism(const AgentieTurism& copie) {
		this->denumire = copie.denumire;
		this->nrExcursii = copie.nrExcursii;
		this->incasariTotale = copie.incasariTotale;
		if (copie.nrTuristi != nullptr) {
			this->nrTuristi = new int[copie.nrExcursii];
			for (int i = 0; i < copie.nrExcursii; i++) {
				this->nrTuristi[i] = copie.nrTuristi[i];
			}
		}
		else {
			this->nrTuristi = nullptr;
		}
	}

	AgentieTurism& operator=(const AgentieTurism& copie) {
		if (this != &copie) {
			if (this->nrTuristi != nullptr) {
				delete[] this->nrTuristi;
				this->nrTuristi = nullptr;
			}
			this->denumire = copie.denumire;
			this->nrExcursii = copie.nrExcursii;
			this->incasariTotale = copie.incasariTotale;
			if (copie.nrTuristi != nullptr) {
				this->nrTuristi = new int[copie.nrExcursii];
				for (int i = 0; i < copie.nrExcursii; i++) {
					this->nrTuristi[i] = copie.nrTuristi[i];
				}
			}
		}
		return *this;
	}

	~AgentieTurism() {
		if (this->nrTuristi != nullptr) {
			delete[] this->nrTuristi;
		}
	}

	string getDenumire() const {
		return this->denumire;
	}

	void setDenumire(string denumireNoua) {
		if (denumireNoua.length() >= 2) {
			this->denumire = denumireNoua;
		}
		else {
			throw exception();
		}
	}

	float getIncasariTotale() const {
		return this->incasariTotale;
	}

	void setIncasariTotale(float incasariNoi) {
		if (incasariNoi >= 0) {
			this->incasariTotale = incasariNoi;
		}
		else {
			throw exception();
		}
	}

	friend ostream& operator<<(ostream& out, const AgentieTurism& a) {
		out << endl << "Denumire: " << a.denumire;
		out << endl << "Nr. excursii: " << a.nrExcursii;
		out << endl << "Incasari totale: " << a.incasariTotale;
		out << endl << "Turisti pe excursie: ";
		for (int i = 0; i < a.nrExcursii; i++) {
			out << a.nrTuristi[i] << " ";
		}
		return out;
	}

	explicit operator float() const {
		return this->incasariTotale;
	}

	float incasarePerTurist() {
		int totalTuristi = 0;
		for (int i = 0; i < this->nrExcursii; i++) {
			totalTuristi += this->nrTuristi[i];
		}
		if (totalTuristi == 0) {
			return 0;
		}
		return this->incasariTotale / totalTuristi;
	}
};

class Turoperator {
private:
	string nume;
	AgentieTurism agentiePrincipala;

public:
	Turoperator(string nume, AgentieTurism agentiePrincipala) : nume(nume), agentiePrincipala(agentiePrincipala) {}

	float incasariAgentiePrincipala() {
		return (float)this->agentiePrincipala;
	}

	friend ostream& operator<<(ostream& out, const Turoperator& t) {
		out << endl << "Turoperator: " << t.nume;
		out << t.agentiePrincipala;
		return out;
	}
};

int main() {
	AgentieTurism a1;
	cout << a1;

	int turisti[] = { 30, 25, 40 };
	AgentieTurism a2("Paralela45", 3, turisti);
	a2.setIncasariTotale(95000);
	cout << a2;

	AgentieTurism a3 = a2;
	cout << a3;

	a1 = a2;
	a1 = a1;
	cout << a1;

	cout << endl << "Denumire a2: " << a2.getDenumire();
	try {
		a2.setIncasariTotale(-500);
	}
	catch (...) {
		cout << endl << "Incasari invalide!";
	}

	cout << endl << "Conversie la float: " << (float)a2;
	cout << endl << "Incasare per turist a2: " << a2.incasarePerTurist();

	Turoperator t("TUI", a2);
	cout << endl << endl << "HAS-A:";
	cout << t;
	cout << endl << "Incasari agentie principala: " << t.incasariAgentiePrincipala();

	return 0;
}