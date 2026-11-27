#include <iostream>
#include <vector>
using namespace std;


class Customer {
private:
	int password;
public:
	string nickname;
	int money;
	int moneybalance = 0;
	void AddMoney();
	void PullMoney();
	void Setname(string newname);
	void Setpassword(int newpassword);
	void Loginname(string lgnname, string nickname);
	void Loginpassword(int lgnpassword, int password);
	void Control(int lgnpassword, string lgnname, bool& success);
	void LookAccount();

};

void Customer::Setname(string newname) {
	cout << "Lutfen kayit olmak istediginiz adinizi giriniz: ";
	cin >> newname;
	nickname = newname;
	cout << "Ad basariyla kaydedildi.\n";
}

void Customer::Setpassword(int newpassword) {
	cout << "\nLutfen yeni sifrenizi giriniz: ";
	while (!(cin >> newpassword)) {
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Lutfen gecerli bir sifre giriniz\n";
	}
	password = newpassword;
}

void Customer::Loginname(string lgnname, string nickname) {
	cout << "Adinizi giriniz: ";
	cin >> lgnname;
}
void Customer::Loginpassword(int lgnpassword, int password) {
	while (!(cin >> lgnpassword)) {
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Lutfen gecerli bir sifre giriniz\n";
	}
}

void Customer::Control(int lgnpassword, string lgnname, bool& success) {
	if (lgnpassword == password && lgnname == nickname) {
		cout << "Giris basarili\n";
		success = true;
	}
	else success = false;
}

void Menu(int& menuchoice) {
	cout << "Hosgeldiniz\n";
	cout << "Lutfen menuden gitmek istediginiz yeri seciniz\n";
	cout << "1- Kayit ol\n";
	cout << "2- Giris yap\n";
	cout << "3- Cikis yap\n";
	cout << "Seciminiz: ";
	while (!(cin >> menuchoice) || menuchoice > 3 || menuchoice < 1) {
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Lutfen gecerli bir islem giriniz\n";
	}

}

void Hata() {
	cout << "Lutfen gecerli bir secim yapiniz\n";
	cout << "Seciminiz: ";
}

void HataMoney() {
	cout << "Lutfen gecerli bir tutar belirtiniz\n";
	cout << "Tutar: ";
}

void Customer::AddMoney() {
	cout << "Eklemek istediginiz tutari belirtiniz(Sadece tamsayiler): ";
	while (!(cin >> money)) {
		HataMoney();
	}
	moneybalance = moneybalance + money;
	cout << "Yeni bakiyeniz: " << moneybalance;
}

void Customer::PullMoney() {
	cout << "Cekmek istediginiz tutari belirtiniz(Sadece tamsayiler): ";
	while (!(cin >> money) || money > moneybalance) {
		HataMoney();
	}
	moneybalance = moneybalance - money;
	cout << "Yeni bakiyeniz: " << moneybalance;
}

void Customer::LookAccount() {
	cout << "Bakiyeniz: " << moneybalance;
}
void Exit() {
	cout << "Cikis yapildi gorusuruz :)";
}

int main() {
	vector<Customer> musteriler;
	while (true) {
		int menuchoice = 0;
		string newname;
		int newpassword = 0;
		string lgnname;
		int lgnpassword;
		int password = 0;
		string nickname;
		bool success = false;
		int ThisIndex = -1;
		int AccountChoice = 0;
		Menu(menuchoice);
		if (menuchoice == 1) {
			cout << "Yeni kayit olusturuluyor\n";
			Customer Yenimusteri;
			Yenimusteri.Setname(newname);
			Yenimusteri.Setpassword(newpassword);
			musteriler.push_back(Yenimusteri);
			cout << "Kayit basariyla olustu\n";
		}

		else if (menuchoice == 2) {
			if (musteriler.empty()) {
				cout << "Sistemde kayitli hicbir musteri yoktur\n";
			}
			else {

				cout << "Adinizi giriniz: ";
				cin.ignore();
				cin >> lgnname;

				cout << "Sifrenizi giriniz: ";
				while (!(cin >> lgnpassword)) {
					cin.clear();
					cin.ignore(1000, '\n');
					cout << "Lutfen gecerli bir sifre giriniz\n";
					cout << "Sifrenizi giriniz: ";
				}

				for (size_t i = 0; i < musteriler.size(); i++) {
					musteriler[i].Control(lgnpassword, lgnname, success);

					if (success) {
						ThisIndex = i;
						break;
					}
				}
				if (!success) {
					cout << "Giris basarisiz\n";
				}
				
				else {
					bool UserSession = true;
					while (UserSession) {
						cout << "Hosgeldiniz " << musteriler[ThisIndex].nickname << "\n";
						cout << "Hangi islemi yapmak istersiniz?\n";
						cout << "1- Para yatir\n";
						cout << "2- Para cek\n";
						cout << "3- Bakiye gor\n";
						cout << "4- Hesaptan cik\n";
						cout << "5- Uygulamadan cik\n";
						while (!(cin >> AccountChoice) || AccountChoice < 1 || AccountChoice > 5) {
							Hata();
						}
						if (AccountChoice == 1) {
							musteriler[ThisIndex].AddMoney();
						}
						else if (AccountChoice == 2) {
							musteriler[ThisIndex].PullMoney();
						}
						else if (AccountChoice == 3) {
							musteriler[ThisIndex].LookAccount();
						}
						else if (AccountChoice == 4) {
							UserSession = false;
						}
						else if (AccountChoice == 5) {
							Exit();
							return 0;
						}
					}
				}
			}
		}
		else if (menuchoice == 3) {
			Exit();
			return 0;
		}
	}
}
