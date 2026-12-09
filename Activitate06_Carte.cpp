#include<iostream>
#include<string>

using namespace std;

class ExceptieCustom : public exception
{
public:
	ExceptieCustom(const char* mesaj) :exception(mesaj) {}
};

class Autor {
private:
	string nume;
	string nationalitate;

public:
	Autor(string nume = "Anonim", string nationalitate = "RO") : nume(nume), nationalitate(nationalitate) {}

	string getNume() const
	{
		return this->nume;
	}

	string getNationalitate() const
	{
		return this->nationalitate;
	}

	void setNume(string nume)
	{
		this->nume = nume;
	}

	void setNationalitate(string nationalitate)
	{
		this->nationalitate = nationalitate;
	}
};

class Publicatie {
protected:
	const int id;
	string titlu;
	float pret;
public:
	static const float PRET_MINIM;
	Publicatie() :id(0), titlu("Necunoscut"), pret(10) {}

	Publicatie(int idP, string titluP, float pretP) :id(idP), titlu(titluP), pret(pretP) {
		if (pret < PRET_MINIM) {
			throw ExceptieCustom("Pretul este prea mic!");
		}
	}

	virtual void afisare() {
		cout << endl << "Id: " << this->id;
		cout << endl << "Titlu: " << this->titlu;
		cout << endl << "Pret: " << this->pret;
	}

	~Publicatie() {}

	virtual int getNrPagini() = 0;
};

const float Publicatie::PRET_MINIM = 5;

class Carte : public Publicatie {
private:
	int nrPagini;
	Autor autor;

public:
	Carte() : Publicatie(), nrPagini(100), autor() {}

	Carte(int id, string titlu, float pret, int nrPagini, string numeAutor, string nationalitateAutor)
		: Publicatie(id, titlu, pret), nrPagini(nrPagini), autor(numeAutor, nationalitateAutor) {
	}

	void afisare() override {
		this->Publicatie::afisare();
		cout << endl << "Nr. pagini: " << this->nrPagini;
		cout << endl << "Autor: " << this->autor.getNume();
		cout << endl << "Nationalitate autor: " << this->autor.getNationalitate();
	}

	int getNrPagini() {
		return this->nrPagini;
	}

	Carte& operator=(const Carte& alta)
	{
		if (this != &alta)
		{
			this->titlu = alta.titlu;
			this->pret = alta.pret;
			this->nrPagini = alta.nrPagini;
			this->autor.setNume(alta.autor.getNume());
			this->autor.setNationalitate(alta.autor.getNationalitate());
		}
		return *this;
	}

	bool operator<(const Carte& c) const
	{
		return this->pret < c.pret;
	}
};

int main() {
	try {
		Carte gresita(9, "Gresita", 1, 50, "Nimeni", "RO");
	}
	catch (ExceptieCustom e) {
		cout << endl << e.what();
	}

	Carte c1(1, "Ion", 35, 300, "Rebreanu", "Romania");
	Carte c2(2, "Morometii", 42.5, 450, "Preda", "Romania");
	Carte c3(3, "Ciuma", 39, 320, "Camus", "Franta");

	c1.afisare();
	cout << endl;
	c2.afisare();
	cout << endl;
	c3.afisare();
	cout << endl;

	cout << endl << "Nr. pagini c2: " << c2.getNrPagini();

	Carte c4;
	c4.afisare();
	cout << endl;

	c4 = c2;
	c4.afisare();
	cout << endl;

	c4 = c4;
	c4.afisare();
	cout << endl;

	if (c1 < c2) {
		cout << endl << "Cartea c1 este mai ieftina decat c2";
	}
	else {
		cout << endl << "Cartea c2 este mai ieftina decat c1";
	}

	Publicatie* p = &c3;
	p->afisare();
	cout << endl << "Nr. pagini prin pointer la baza: " << p->getNrPagini();

	return 0;
}