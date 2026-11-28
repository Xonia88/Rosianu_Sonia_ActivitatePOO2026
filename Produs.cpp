#include<iostream>
#include<cstring>

using namespace std;

class Produs {
private:
	char* nume;
	float pret;
	char* categorie;
	int stoc;
	float discount;
public:
	Produs() {
		this->nume = new char[strlen("Produs necunoscut") + 1];
		strcpy_s(this->nume, strlen("Produs necunoscut") + 1, "Produs necunoscut");
		this->pret = 0;
		this->categorie = new char[strlen("Necategorizat") + 1];
		strcpy_s(this->categorie, strlen("Necategorizat") + 1, "Necategorizat");
		this->stoc = 0;
		this->discount = 0;
	}

	Produs(const char* nume, float pret, const char* categorie, int stoc, float discount) {
		if (nume != nullptr && strlen(nume) >= 2) {
			this->nume = new char[strlen(nume) + 1];
			strcpy_s(this->nume, strlen(nume) + 1, nume);
		}
		else {
			this->nume = new char[strlen("Produs necunoscut") + 1];
			strcpy_s(this->nume, strlen("Produs necunoscut") + 1, "Produs necunoscut");
		}

		if (pret > 0) {
			this->pret = pret;
		}
		else {
			this->pret = 0;
		}

		if (categorie != nullptr && strlen(categorie) >= 2) {
			this->categorie = new char[strlen(categorie) + 1];
			strcpy_s(this->categorie, strlen(categorie) + 1, categorie);
		}
		else {
			this->categorie = new char[strlen("Necategorizat") + 1];
			strcpy_s(this->categorie, strlen("Necategorizat") + 1, "Necategorizat");
		}

		if (stoc >= 0) {
			this->stoc = stoc;
		}
		else {
			this->stoc = 0;
		}

		if (discount >= 0 && discount <= 100) {
			this->discount = discount;
		}
		else {
			this->discount = 0;
		}
	}

	Produs(const Produs& copie) {
		if (copie.nume != nullptr) {
			this->nume = new char[strlen(copie.nume) + 1];
			strcpy_s(this->nume, strlen(copie.nume) + 1, copie.nume);
		}
		else {
			this->nume = nullptr;
		}
		if (copie.categorie != nullptr) {
			this->categorie = new char[strlen(copie.categorie) + 1];
			strcpy_s(this->categorie, strlen(copie.categorie) + 1, copie.categorie);
		}
		else {
			this->categorie = nullptr;
		}
		this->pret = copie.pret;
		this->stoc = copie.stoc;
		this->discount = copie.discount;
	}

	Produs& operator=(const Produs& copie) {
		if (this != &copie) {
			if (this->nume != nullptr) {
				delete[] this->nume;
				this->nume = nullptr;
			}
			if (this->categorie != nullptr) {
				delete[] this->categorie;
				this->categorie = nullptr;
			}

			if (copie.nume != nullptr) {
				this->nume = new char[strlen(copie.nume) + 1];
				strcpy_s(this->nume, strlen(copie.nume) + 1, copie.nume);
			}
			if (copie.categorie != nullptr) {
				this->categorie = new char[strlen(copie.categorie) + 1];
				strcpy_s(this->categorie, strlen(copie.categorie) + 1, copie.categorie);
			}
			this->pret = copie.pret;
			this->stoc = copie.stoc;
			this->discount = copie.discount;
		}
		return *this;
	}

	float getPret() {
		return this->pret;
	}

	void setPret(float pretNou) {
		if (pretNou > 0) {
			this->pret = pretNou;
		}
		else {
			throw exception();
		}
	}

	int getStoc() {
		return this->stoc;
	}

	void setStoc(int stocNou) {
		if (stocNou >= 0) {
			this->stoc = stocNou;
		}
		else {
			throw exception();
		}
	}

	float getDiscount() {
		return this->discount;
	}

	void setDiscount(float discountNou) {
		if (discountNou >= 0 && discountNou <= 100) {
			this->discount = discountNou;
		}
		else {
			throw exception();
		}
	}

	void afisare() {
		cout << endl << "Nume: " << this->nume;
		cout << endl << "Pret: " << this->pret << " lei";
		cout << endl << "Categorie: " << this->categorie;
		cout << endl << "Stoc: " << this->stoc << " bucati";
		cout << endl << "Discount: " << this->discount << "%";
	}

	~Produs() {
		cout << endl << "S-a apelat destructorul!";
		if (this->nume != nullptr) {
			delete[] this->nume;
		}
		if (this->categorie != nullptr) {
			delete[] this->categorie;
		}
	}
};

void main() {
	Produs p1;
	p1.afisare();

	Produs p2("Laptop", 4500, "Electronice", 12, 10);
	p2.afisare();

	Produs p3("A", -50, "", -3, 150);
	p3.afisare();

	Produs* p4 = new Produs("Cafea", 35.5, "Alimente", 40, 5);
	p4->afisare();
	delete p4;

	Produs p5 = p2;
	p5.afisare();

	cout << endl << "Pret: " << p5.getPret();
	p5.setPret(4200);
	try {
		p5.setPret(-1);
	}
	catch (...) {
		cout << endl << "Pret invalid!";
	}

	cout << endl << "Stoc: " << p5.getStoc();
	p5.setStoc(8);
	try {
		p5.setStoc(-5);
	}
	catch (...) {
		cout << endl << "Stoc invalid!";
	}

	cout << endl << "Discount: " << p5.getDiscount();
	p5.setDiscount(15);
	try {
		p5.setDiscount(120);
	}
	catch (...) {
		cout << endl << "Discount invalid!";
	}

	p5.afisare();

	p1 = p2;
	p1.afisare();

	p1 = p1;
	p1.afisare();
}