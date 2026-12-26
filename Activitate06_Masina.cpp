#include<iostream>
#include<string>

using namespace std;

class ExceptieCustom : public exception
{
public:
	ExceptieCustom(const char* mesaj) :exception(mesaj) {}
};

class Proprietar {
private:
	string nume;
	string oras;

public:
	Proprietar(string nume = "Anonim", string oras = "Bucuresti") : nume(nume), oras(oras) {}

	string getNume() const
	{
		return this->nume;
	}

	string getOras() const
	{
		return this->oras;
	}

	void setNume(string nume)
	{
		this->nume = nume;
	}

	void setOras(string oras)
	{
		this->oras = oras;
	}
};

class Vehicul {
protected:
	const int id;
	string model;
	float pret;
public:
	static const float PRET_MINIM;
	Vehicul() :id(0), model("Necunoscut"), pret(1000) {}

	Vehicul(int idV, string modelV, float pretV) :id(idV), model(modelV), pret(pretV) {
		if (pret < PRET_MINIM) {
			throw ExceptieCustom("Pretul este prea mic!");
		}
	}

	virtual void afisare() {
		cout << endl << "Id: " << this->id;
		cout << endl << "Model: " << this->model;
		cout << endl << "Pret: " << this->pret;
	}

	~Vehicul() {}

	virtual int getNrLocuri() = 0;
};

const float Vehicul::PRET_MINIM = 500;

class Masina : public Vehicul {
private:
	int nrLocuri;
	Proprietar proprietar;

public:
	Masina() : Vehicul(), nrLocuri(5), proprietar() {}

	Masina(int id, string model, float pret, int nrLocuri, string numeProprietar, string orasProprietar)
		: Vehicul(id, model, pret), nrLocuri(nrLocuri), proprietar(numeProprietar, orasProprietar) {
	}

	void afisare() override {
		this->Vehicul::afisare();
		cout << endl << "Nr. locuri: " << this->nrLocuri;
		cout << endl << "Proprietar: " << this->proprietar.getNume();
		cout << endl << "Oras proprietar: " << this->proprietar.getOras();
	}

	int getNrLocuri() {
		return this->nrLocuri;
	}

	Masina& operator=(const Masina& alta)
	{
		if (this != &alta)
		{
			this->model = alta.model;
			this->pret = alta.pret;
			this->nrLocuri = alta.nrLocuri;
			this->proprietar.setNume(alta.proprietar.getNume());
			this->proprietar.setOras(alta.proprietar.getOras());
		}
		return *this;
	}

	bool operator<(const Masina& m) const
	{
		return this->pret < m.pret;
	}
};

int main() {
	try {
		Masina gresita(9, "Gresita", 100, 5, "Nimeni", "Iasi");
	}
	catch (ExceptieCustom e) {
		cout << endl << e.what();
	}

	Masina m1(1, "Logan", 9000, 5, "Popescu", "Bucuresti");
	Masina m2(2, "Duster", 15000, 5, "Ionescu", "Cluj");
	Masina m3(3, "Spring", 12000, 4, "Georgescu", "Timisoara");

	m1.afisare();
	cout << endl;
	m2.afisare();
	cout << endl;
	m3.afisare();
	cout << endl;

	cout << endl << "Nr. locuri m3: " << m3.getNrLocuri();

	Masina m4;
	m4.afisare();
	cout << endl;

	m4 = m2;
	m4.afisare();
	cout << endl;

	m4 = m4;
	m4.afisare();
	cout << endl;

	if (m1 < m2) {
		cout << endl << "Masina m1 este mai ieftina decat m2";
	}
	else {
		cout << endl << "Masina m2 este mai ieftina decat m1";
	}

	Vehicul* v = &m3;
	v->afisare();
	cout << endl << "Nr. locuri prin pointer la baza: " << v->getNrLocuri();

	return 0;
}