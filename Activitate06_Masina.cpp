#include<iostream>
#include<string>
#include<fstream>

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

	friend ofstream& operator<<(ofstream& fout, const Masina& m)
	{
		fout << m.id << " " << m.model << " " << m.pret
			<< " " << m.nrLocuri << " " << m.proprietar.getNume()
			<< " " << m.proprietar.getOras() << endl;

		return fout;
	}

	friend ifstream& operator>>(ifstream& fin, Masina& m)
	{
		int id;
		string model;
		float pret;
		int nrLocuri;
		string numeProprietar;
		string orasProprietar;

		if (fin >> id >> model >> pret >> nrLocuri >> numeProprietar >> orasProprietar)
		{
			Masina copieMasina(id, model, pret, nrLocuri, numeProprietar, orasProprietar);
			m = copieMasina;
		}
		return fin;
	}

	void serializareBinara(ofstream& fout) const
	{
		fout.write(reinterpret_cast<const char*>(&this->id), sizeof(this->id));

		int lungimeModel = this->model.size();
		fout.write(reinterpret_cast<const char*>(&lungimeModel), sizeof(lungimeModel));
		fout.write(this->model.c_str(), sizeof(this->model[0]) * lungimeModel);

		fout.write(reinterpret_cast<const char*>(&this->pret), sizeof(this->pret));

		fout.write(reinterpret_cast<const char*>(&this->nrLocuri), sizeof(this->nrLocuri));

		int lungimeNume = this->proprietar.getNume().size();
		fout.write(reinterpret_cast<const char*>(&lungimeNume), sizeof(lungimeNume));
		fout.write(this->proprietar.getNume().c_str(), sizeof(this->proprietar.getNume()[0]) * lungimeNume);

		int lungimeOras = this->proprietar.getOras().size();
		fout.write(reinterpret_cast<const char*>(&lungimeOras), sizeof(lungimeOras));
		fout.write(this->proprietar.getOras().c_str(), sizeof(this->proprietar.getOras()[0]) * lungimeOras);
	}

	void deserializareBinara(ifstream& fin)
	{
		int id;
		int lungimeModel;
		string model;
		float pret;
		int nrLocuri;
		int lungimeNume;
		string numeProprietar;
		int lungimeOras;
		string orasProprietar;

		fin.read(reinterpret_cast<char*>(&id), sizeof(id));

		fin.read(reinterpret_cast<char*>(&lungimeModel), sizeof(lungimeModel));
		model.resize(lungimeModel);
		fin.read(&model[0], sizeof(model[0]) * lungimeModel);

		fin.read(reinterpret_cast<char*>(&pret), sizeof(pret));

		fin.read(reinterpret_cast<char*>(&nrLocuri), sizeof(nrLocuri));

		fin.read(reinterpret_cast<char*>(&lungimeNume), sizeof(lungimeNume));
		numeProprietar.resize(lungimeNume);
		fin.read(&numeProprietar[0], sizeof(numeProprietar[0]) * lungimeNume);

		fin.read(reinterpret_cast<char*>(&lungimeOras), sizeof(lungimeOras));
		orasProprietar.resize(lungimeOras);
		fin.read(&orasProprietar[0], sizeof(orasProprietar[0]) * lungimeOras);

		if (fin)
		{
			Masina copieMasina(id, model, pret, nrLocuri, numeProprietar, orasProprietar);
			*this = copieMasina;
		}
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

	cout << "\n\n======= text ======\n";

	ofstream fout("masini.txt");
	if (!fout.is_open())
	{
		throw ExceptieCustom("Nu s-a putut deschide fisierul pentru scriere.");
	}
	fout << m1 << m2 << m3;
	fout.close();

	ifstream fin("masini.txt");
	if (!fin.is_open())
	{
		throw ExceptieCustom("Nu s-a putut deschide fisierul pentru citire.");
	}

	Masina masinaCitita;
	cout << endl << endl << "Citite din fisier:";
	while (fin >> masinaCitita) {
		masinaCitita.afisare();
		cout << endl;
	}
	fin.close();

	cout << "\n======= binar ======\n";

	ofstream foutBinar("masini.bin", ios::binary);
	if (!foutBinar.is_open())
	{
		throw ExceptieCustom("Nu s-a putut deschide fisierul binar pentru scriere.");
	}
	m1.serializareBinara(foutBinar);
	m2.serializareBinara(foutBinar);
	m3.serializareBinara(foutBinar);
	foutBinar.close();

	ifstream finBinar("masini.bin", ios::binary);
	if (!finBinar.is_open())
	{
		throw ExceptieCustom("Nu s-a putut deschide fisierul binar pentru citire.");
	}

	Masina masinaCititaBinar;
	cout << endl << endl << "Citite din fisier binar:";
	while (finBinar.peek() != EOF)
	{
		masinaCititaBinar.deserializareBinara(finBinar);
		if (!finBinar) break;
		masinaCititaBinar.afisare();
		cout << endl;
	}
	finBinar.close();

	return 0;
}