#include<iostream>
#include<string>
#include<fstream>
#include<set>

using namespace std;

class SalaFitness {
protected:
	string denumire;
	int nrMembri;
	float pretAbonament;
	int* antrenamenteLunare;

public:
	SalaFitness() {
		this->denumire = "";
		this->nrMembri = 0;
		this->pretAbonament = 0;
		this->antrenamenteLunare = nullptr;
	}

	SalaFitness(string denumire, int nrMembri, int* antrenamenteLunare) {
		this->denumire = denumire;
		this->pretAbonament = 0;
		if (nrMembri > 0 && antrenamenteLunare != nullptr) {
			this->nrMembri = nrMembri;
			this->antrenamenteLunare = new int[nrMembri];
			for (int i = 0; i < nrMembri; i++) {
				this->antrenamenteLunare[i] = antrenamenteLunare[i];
			}
		}
		else {
			this->nrMembri = 0;
			this->antrenamenteLunare = nullptr;
		}
	}

	SalaFitness(const SalaFitness& copie) {
		this->denumire = copie.denumire;
		this->nrMembri = copie.nrMembri;
		this->pretAbonament = copie.pretAbonament;
		if (copie.antrenamenteLunare != nullptr) {
			this->antrenamenteLunare = new int[copie.nrMembri];
			for (int i = 0; i < copie.nrMembri; i++) {
				this->antrenamenteLunare[i] = copie.antrenamenteLunare[i];
			}
		}
		else {
			this->antrenamenteLunare = nullptr;
		}
	}

	SalaFitness& operator=(const SalaFitness& copie) {
		if (this != &copie) {
			if (this->antrenamenteLunare != nullptr) {
				delete[] this->antrenamenteLunare;
				this->antrenamenteLunare = nullptr;
			}
			this->denumire = copie.denumire;
			this->nrMembri = copie.nrMembri;
			this->pretAbonament = copie.pretAbonament;
			if (copie.antrenamenteLunare != nullptr) {
				this->antrenamenteLunare = new int[copie.nrMembri];
				for (int i = 0; i < copie.nrMembri; i++) {
					this->antrenamenteLunare[i] = copie.antrenamenteLunare[i];
				}
			}
		}
		return *this;
	}

	virtual ~SalaFitness() {
		if (this->antrenamenteLunare != nullptr) {
			delete[] this->antrenamenteLunare;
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

	float getPretAbonament() {
		return this->pretAbonament;
	}

	void setPretAbonament(float pretNou) {
		if (pretNou >= 0) {
			this->pretAbonament = pretNou;
		}
		else {
			throw exception();
		}
	}

	friend ostream& operator<<(ostream& out, const SalaFitness& s) {
		out << endl << "Denumire: " << s.denumire;
		out << endl << "Nr. membri: " << s.nrMembri;
		out << endl << "Pret abonament: " << s.pretAbonament;
		out << endl << "Antrenamente lunare: ";
		for (int i = 0; i < s.nrMembri; i++) {
			out << s.antrenamenteLunare[i] << " ";
		}
		return out;
	}

	bool operator==(const SalaFitness& s) {
		return this->pretAbonament == s.pretAbonament;
	}

	float mediaAntrenamente() {
		if (this->nrMembri == 0) {
			return 0;
		}
		int total = 0;
		for (int i = 0; i < this->nrMembri; i++) {
			total += this->antrenamenteLunare[i];
		}
		return (float)total / this->nrMembri;
	}

	virtual float calculeazaVenit() {
		return this->nrMembri * this->pretAbonament;
	}

	virtual void afisare() {
		cout << *this;
		cout << endl << "Venit: " << this->calculeazaVenit();
	}

	bool operator<(const SalaFitness& s) const {
		return this->denumire < s.denumire;
	}

	void serializareBinara(ofstream& fout) const {
		int lungimeDenumire = this->denumire.size();
		fout.write(reinterpret_cast<const char*>(&lungimeDenumire), sizeof(lungimeDenumire));
		fout.write(this->denumire.c_str(), sizeof(this->denumire[0]) * lungimeDenumire);

		fout.write(reinterpret_cast<const char*>(&this->nrMembri), sizeof(this->nrMembri));
		fout.write(reinterpret_cast<const char*>(&this->pretAbonament), sizeof(this->pretAbonament));

		for (int i = 0; i < this->nrMembri; i++) {
			fout.write(reinterpret_cast<const char*>(&this->antrenamenteLunare[i]), sizeof(this->antrenamenteLunare[i]));
		}
	}

	void deserializareBinara(ifstream& fin) {
		int lungimeDenumire;
		fin.read(reinterpret_cast<char*>(&lungimeDenumire), sizeof(lungimeDenumire));
		string denumire;
		denumire.resize(lungimeDenumire);
		fin.read(&denumire[0], sizeof(denumire[0]) * lungimeDenumire);

		int nrMembri;
		float pretAbonament;
		fin.read(reinterpret_cast<char*>(&nrMembri), sizeof(nrMembri));
		fin.read(reinterpret_cast<char*>(&pretAbonament), sizeof(pretAbonament));

		int* antrenamente = nullptr;
		if (nrMembri > 0) {
			antrenamente = new int[nrMembri];
			for (int i = 0; i < nrMembri; i++) {
				fin.read(reinterpret_cast<char*>(&antrenamente[i]), sizeof(antrenamente[i]));
			}
		}

		if (fin) {
			SalaFitness copieSala(denumire, nrMembri, antrenamente);
			copieSala.setPretAbonament(pretAbonament);
			*this = copieSala;
		}

		if (antrenamente != nullptr) {
			delete[] antrenamente;
		}
	}
};

class SalaPremium : public SalaFitness {
private:
	int nrAntrenoriPersonali;
	float taxaSpa;

public:
	SalaPremium() : SalaFitness() {
		this->nrAntrenoriPersonali = 0;
		this->taxaSpa = 0;
	}

	SalaPremium(string denumire, int nrMembri, int* antrenamenteLunare, int nrAntrenoriPersonali, float taxaSpa)
		: SalaFitness(denumire, nrMembri, antrenamenteLunare) {
		this->nrAntrenoriPersonali = nrAntrenoriPersonali;
		this->taxaSpa = taxaSpa;
	}

	float calculeazaVenit() override {
		return this->nrMembri * (this->pretAbonament + this->taxaSpa);
	}

	void afisare() override {
		this->SalaFitness::afisare();
		cout << endl << "Nr. antrenori personali: " << this->nrAntrenoriPersonali;
		cout << endl << "Taxa spa: " << this->taxaSpa;
	}
};

int main() {
	SalaFitness s1;
	cout << s1;

	int antrenamente[] = { 12, 8, 15, 4 };
	SalaFitness s2("WorldClass", 4, antrenamente);
	s2.setPretAbonament(250);
	cout << s2;

	SalaFitness s3 = s2;
	cout << s3;

	s1 = s2;
	s1 = s1;
	cout << s1;

	s2.setDenumire("WorldClass Unirii");
	cout << endl << "Denumire noua: " << s2.getDenumire();
	try {
		s2.setPretAbonament(-1);
	}
	catch (...) {
		cout << endl << "Pret invalid!";
	}

	if (s2 == s3) {
		cout << endl << "s2 si s3 au acelasi pret al abonamentului";
	}
	else {
		cout << endl << "s2 si s3 au preturi diferite";
	}

	cout << endl << "Media antrenamentelor in s2: " << s2.mediaAntrenamente();

	ofstream fout("sali.bin", ios::binary);
	if (!fout.is_open()) {
		return 1;
	}
	s2.serializareBinara(fout);
	s3.serializareBinara(fout);
	fout.close();

	ifstream fin("sali.bin", ios::binary);
	if (!fin.is_open()) {
		return 1;
	}
	SalaFitness sCitita;
	cout << endl << endl << "Citite din fisier binar:";
	while (fin.peek() != EOF) {
		sCitita.deserializareBinara(fin);
		if (!fin) break;
		cout << sCitita;
	}
	fin.close();

	cout << endl << endl << "IS-A si virtualizare:";
	int antrenamentePremium[] = { 20, 18 };
	SalaFitness* sali[2];
	sali[0] = new SalaFitness(s2);
	sali[1] = new SalaPremium("Stay Fit Premium", 2, antrenamentePremium, 3, 150);
	sali[1]->setPretAbonament(400);
	for (int i = 0; i < 2; i++) {
		sali[i]->afisare();
		cout << endl;
	}
	for (int i = 0; i < 2; i++) {
		delete sali[i];
	}

	cout << endl << "STL - set (denumiri unice):";
	set<SalaFitness> setSali;
	int a1[] = { 5 };
	int a2[] = { 7, 9 };
	SalaFitness x1("Gold Gym", 1, a1);
	SalaFitness x2("Gold Gym", 2, a2);
	SalaFitness x3("18 Gym", 2, a2);
	setSali.insert(s2);
	setSali.insert(s3);
	setSali.insert(x1);
	setSali.insert(x2);
	setSali.insert(x3);

	for (set<SalaFitness>::iterator it = setSali.begin(); it != setSali.end(); it++) {
		cout << *it;
	}
	cout << endl << "Nr. sali unice: " << setSali.size();

	return 0;
}