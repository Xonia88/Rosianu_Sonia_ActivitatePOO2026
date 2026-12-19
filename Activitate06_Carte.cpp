#include<iostream>
#include<string>
#include<fstream>
#include<vector>
#include<list>
#include<set>
#include<map>
#include<stack>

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

	friend ofstream& operator<<(ofstream& fout, const Carte& c)
	{
		fout << c.id << " " << c.titlu << " " << c.pret
			<< " " << c.nrPagini << " " << c.autor.getNume()
			<< " " << c.autor.getNationalitate() << endl;

		return fout;
	}

	friend ifstream& operator>>(ifstream& fin, Carte& c)
	{
		int id;
		string titlu;
		float pret;
		int nrPagini;
		string numeAutor;
		string nationalitateAutor;

		if (fin >> id >> titlu >> pret >> nrPagini >> numeAutor >> nationalitateAutor)
		{
			Carte copieCarte(id, titlu, pret, nrPagini, numeAutor, nationalitateAutor);
			c = copieCarte;
		}
		return fin;
	}

	void serializareBinara(ofstream& fout) const
	{
		fout.write(reinterpret_cast<const char*>(&this->id), sizeof(this->id));

		int lungimeTitlu = this->titlu.size();
		fout.write(reinterpret_cast<const char*>(&lungimeTitlu), sizeof(lungimeTitlu));
		fout.write(this->titlu.c_str(), sizeof(this->titlu[0]) * lungimeTitlu);

		fout.write(reinterpret_cast<const char*>(&this->pret), sizeof(this->pret));

		fout.write(reinterpret_cast<const char*>(&this->nrPagini), sizeof(this->nrPagini));

		int lungimeNume = this->autor.getNume().size();
		fout.write(reinterpret_cast<const char*>(&lungimeNume), sizeof(lungimeNume));
		fout.write(this->autor.getNume().c_str(), sizeof(this->autor.getNume()[0]) * lungimeNume);

		int lungimeNationalitate = this->autor.getNationalitate().size();
		fout.write(reinterpret_cast<const char*>(&lungimeNationalitate), sizeof(lungimeNationalitate));
		fout.write(this->autor.getNationalitate().c_str(), sizeof(this->autor.getNationalitate()[0]) * lungimeNationalitate);
	}

	void deserializareBinara(ifstream& fin)
	{
		int id;
		int lungimeTitlu;
		string titlu;
		float pret;
		int nrPagini;
		int lungimeNume;
		string numeAutor;
		int lungimeNationalitate;
		string nationalitateAutor;

		fin.read(reinterpret_cast<char*>(&id), sizeof(id));

		fin.read(reinterpret_cast<char*>(&lungimeTitlu), sizeof(lungimeTitlu));
		titlu.resize(lungimeTitlu);
		fin.read(&titlu[0], sizeof(titlu[0]) * lungimeTitlu);

		fin.read(reinterpret_cast<char*>(&pret), sizeof(pret));

		fin.read(reinterpret_cast<char*>(&nrPagini), sizeof(nrPagini));

		fin.read(reinterpret_cast<char*>(&lungimeNume), sizeof(lungimeNume));
		numeAutor.resize(lungimeNume);
		fin.read(&numeAutor[0], sizeof(numeAutor[0]) * lungimeNume);

		fin.read(reinterpret_cast<char*>(&lungimeNationalitate), sizeof(lungimeNationalitate));
		nationalitateAutor.resize(lungimeNationalitate);
		fin.read(&nationalitateAutor[0], sizeof(nationalitateAutor[0]) * lungimeNationalitate);

		if (fin)
		{
			Carte copieCarte(id, titlu, pret, nrPagini, numeAutor, nationalitateAutor);
			*this = copieCarte;
		}
	}

	bool operator<(const Carte& c) const
	{
		return this->pret < c.pret;
	}
};

template<typename T>
class StatisticaInterface {
public:
	virtual T suma(T a, T b) = 0;
	virtual T medie(T a, T b) = 0;
};

template<typename T>
class Statistica : public StatisticaInterface<T> {
public:
	T suma(T a, T b) {
		return a + b;
	}

	T medie(T a, T b) {
		return (a + b) / 2;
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

	cout << "\n\n======= text ======\n";

	ofstream fout("carti.txt");
	if (!fout.is_open())
	{
		throw ExceptieCustom("Nu s-a putut deschide fisierul pentru scriere.");
	}
	fout << c1 << c2 << c3;
	fout.close();

	ifstream fin("carti.txt");
	if (!fin.is_open())
	{
		throw ExceptieCustom("Nu s-a putut deschide fisierul pentru citire.");
	}

	Carte carteCitita;
	cout << endl << endl << "Citite din fisier:";
	while (fin >> carteCitita) {
		carteCitita.afisare();
		cout << endl;
	}
	fin.close();

	cout << "\n======= binar ======\n";

	ofstream foutBinar("carti.bin", ios::binary);
	if (!foutBinar.is_open())
	{
		throw ExceptieCustom("Nu s-a putut deschide fisierul binar pentru scriere.");
	}
	c1.serializareBinara(foutBinar);
	c2.serializareBinara(foutBinar);
	c3.serializareBinara(foutBinar);
	foutBinar.close();

	ifstream finBinar("carti.bin", ios::binary);
	if (!finBinar.is_open())
	{
		throw ExceptieCustom("Nu s-a putut deschide fisierul binar pentru citire.");
	}

	Carte carteCititaBinar;
	cout << endl << endl << "Citite din fisier binar:";
	while (finBinar.peek() != EOF)
	{
		carteCititaBinar.deserializareBinara(finBinar);
		if (!finBinar) break;
		carteCititaBinar.afisare();
		cout << endl;
	}
	finBinar.close();

	cout << "\n======= template ======\n";

	StatisticaInterface<int>* statInt = new Statistica<int>();
	cout << endl << statInt->suma(300, 450);
	delete statInt;

	StatisticaInterface<float>* statFloat = new Statistica<float>();
	cout << endl << statFloat->medie(35, 42.5);
	delete statFloat;

	cout << "\n\n======= stl ======\n\n";

	vector<int> v;
	v.push_back(c1.getNrPagini());
	v.push_back(c2.getNrPagini());
	v.push_back(c3.getNrPagini());

	for (unsigned int i = 0; i < v.size(); i++)
	{
		cout << v.at(i) << " ";
	}
	cout << endl;

	v.pop_back();

	for (vector<int>::iterator it = v.begin(); it != v.end(); it++)
	{
		cout << *it << " ";
	}
	cout << endl;

	list<string> l;
	l.push_back("Ion");
	l.push_back("Morometii");
	l.push_front("Ciuma");

	for (list<string>::iterator it = l.begin(); it != l.end(); it++)
	{
		cout << *it << " ";
	}
	cout << endl;

	set<Carte> s;
	s.insert(c2);
	s.insert(c1);
	s.insert(c3);

	for (Carte c : s)
	{
		c.afisare();
	}
	cout << endl;

	map<int, string> m;
	m.insert(make_pair(1, "Ion"));
	m.insert(pair<int, string>(2, "Morometii"));

	cout << endl << m[2] << endl;

	stack<string> st;
	st.push("Ion");
	st.push("Morometii");
	st.push("Ciuma");

	while (!st.empty())
	{
		cout << st.top() << endl;
		st.pop();
	}

	return 0;
}