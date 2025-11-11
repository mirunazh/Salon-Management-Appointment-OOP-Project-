# include <iostream>
# include <fstream>
# include <string>
# include <vector>
# include <map>
# include <list>
# include <set>
# include <regex>
# include <ctime>
# include <algorithm>
class ManagerVIP;
class Angajat;
using namespace std;
map<string, vector<string>> functieCompatibilitati =
{
    {"Hair-Stylist", {"Tuns bob", "Tuns in trepte", "Spalat + uscat", "Coafura blowout"}},
    {"Barber", {"Tuns barbati", "Barbierit clasic"}},
    {"Nail Artist", {"Manichiura cu gel", "Manichiura clasica", "Manichiura cu acryl"}},
    {"Cosmetician", {"Tratament facial", "Pensat sprancene"}}
};
/// clasa Serviciu = clasa 1
class Serviciu
{
private:
    string denumire;
    float pret;
    string postCompatibil;
    int durataInMinute;
public:
    /* constructorul cu toti parametrii */
    Serviciu(string denumire, float pret, string postCompatibil, int durataInMinute)
    {
        if (pret < 0)
            throw domain_error("Pretul nu poate fi negativ!");
        if (durataInMinute <= 0)
            throw invalid_argument("Durata trebuie sa fie strict pozitiva!");
        if (denumire.empty())
            throw invalid_argument("Denumirea serviciului nu poate fi goala!");
        if (postCompatibil.empty())
            throw invalid_argument("Postul compatibil nu poate fi gol!");
        if (!Serviciu::esteServiciuValid(denumire))
            throw logic_error("Serviciul nu este recunoscut in lista de servicii!");
        this->denumire = denumire;
        this->pret = pret;
        this->postCompatibil = postCompatibil;
        this->durataInMinute = durataInMinute;
    }
    /* constructorul fara parametri */
    Serviciu()
    {
        denumire = "nespecificat";
        pret = -1;
        postCompatibil = "nespecificat";
        durataInMinute = -1;
    }
    /* constructor partial 1: doar denumire si postCompatibil, inca indisponibil pentru clienti */
    Serviciu(string denumire, string postCompatibil)
    {
        this->denumire = denumire;
        pret = -1;
        this->postCompatibil = postCompatibil;
        durataInMinute = -1;
    }
    /* constructor partial 2: doar denumire si pret, inca nu exista angajati calificati care sa execute serviciul */
    Serviciu(string denumire, float pret)
    {
        this->denumire = denumire;
        this->pret = pret;
        postCompatibil = "nespecificat";
        durataInMinute = -1;
    }
    /* destructorul */
    ~Serviciu() { }
    /* getteri si setteri */
    const string& getDenumire() const
    {
        return denumire;
    }
    const string& getPostCompatibil() const
    {
        return postCompatibil;
    }
    float getPret() const
    {
        return pret;
    }
    int getDurata() const{
    return durataInMinute;}
    static bool esteServiciuValid(const string& serviciuCautat) {
        for (const auto& pereche : functieCompatibilitati) {
            const vector<string>& listaServicii = pereche.second;
            if (find(listaServicii.begin(), listaServicii.end(), serviciuCautat) != listaServicii.end()) {
                return true;
            }
        }
        return false;
    }

    /* supraincarcarea operatorului de citire */
    friend istream& operator>> (istream& CIN, Serviciu& Entitate)
    {
        cout << "Denumirea serviciului: ";
        getline(CIN, Entitate.denumire);
        while (!esteServiciuValid(Entitate.denumire)) {
            cout << "Serviciul pe care vreti sa-l introduceti nu este recunoscut. Alegeti unul din lista urmatoare: Tuns bob, Tuns in trepte, Spalat + uscat, Coafura blowout, Tuns barbati, Barbierit clasic, Manichiura cu gel, Manichiura clasica, Manichiura cu acryl, Tratament facial, Pensat sprancene." << endl;
            getline(CIN, Entitate.denumire);
        }
        cout << "Durata serviciului in minute: ";
        CIN >> Entitate.durataInMinute;
        while (Entitate.durataInMinute <=0) {
            cout << "Un serviciu nu poate fi realizat in timp negativ. Va rugam, introduceti un numar natural strict pozitiv!" << endl;
            cout << "Reintroduceti durata: ";
            CIN >> Entitate.durataInMinute;
        }
        cout << "Pretul serviciului in lei: ";
        CIN >> Entitate.pret;
        CIN.ignore();
        cout << "-----------------------------------------" << endl;
        return CIN;
    }
    /* supraincarcarea operatorului de afisare */
    friend ostream& operator<<(ostream& COUT, const Serviciu& s)
    {
        COUT << "--------------- SERVICIU ---------------" << endl;
        COUT << "Denumire: " << s.denumire << endl;
        COUT << "Pret: " << s.pret << " lei" << endl;
        COUT << "Durata: " << s.durataInMinute << endl;
        COUT << "Post compatibil: " << s.postCompatibil << endl;
        COUT << "----------------------------------------\n";
        return COUT;
    }
};
void testeazaExceptiiServiciu() {
    try {
        Serviciu s1("Tuns bob", -40, "Hair-Stylist", 30);
    } catch (const domain_error& e) {
        cout << "[EROARE]: " << e.what() << endl;
    }
    try {
        Serviciu s2("Manichiura", 50, "Nail Artist", 0);
    } catch (const invalid_argument& e) {
        cout << "[EROARE]: " << e.what() << endl;
    }
    try {
        Serviciu s3("", 50, "Barber", 20);
    } catch (const invalid_argument& e) {
        cout << "[EROARE]: " << e.what() << endl;
    }
    try {
        Serviciu s4("Tuns in scari", 50, "Barber", 20);
    } catch (const logic_error& e) {
        cout << "[EROARE]: " << e.what() << endl;
    }
    try {
        Serviciu s5("Spalat + uscat", 30, "", 25);
    } catch (const invalid_argument& e) {
        cout << "[EROARE]: " << e.what() << endl;
    }
    try {
        Serviciu s6("Tratament facial", 9999999999, "Cosmetician", 30);
        if (s6.getPret() > 10000)
            throw overflow_error("Pretul este prea mare si depaseste limita sistemului.");
    } catch (const overflow_error& e) {
        cout << "EROARE: " << e.what() << endl;
    }
}

/// clasa Salon = clasa 2
/// vreau sa fac mai intai clasele independente, care nu folosesc compunere
/// fac clasa Salon, mai intai doar cu lista de servicii
class Salon
{
private:
    string codUnicSalon;
    string judet;
    string localitate;
    string strada;
    string numar;
    string numarContact;
    vector<Serviciu> listaServicii;
public:
    /* constructorul cu toti parametrii */
    Salon (string codUnicSalon, string judet, string localitate, string strada, string numar, string numarContact, vector<Serviciu> servicii)
    {
        this->codUnicSalon = codUnicSalon;
        this->judet = judet;
        this->localitate = localitate;
        this->strada = strada;
        this->numar = numar;
        this->numarContact = numarContact;
        this->listaServicii = servicii;
    }
    /* constructorul fara parametri */
    Salon()
    {
        codUnicSalon = "inexistent";
        judet = "nespecificat";
        localitate = "nespecificat";
        strada = "nespecificat";
        numar = "0";
        numarContact = "nespecificat";
    }
    /* destructorul */
    ~Salon()
    {
        /*if (listaServicii != nullptr) {
            delete[] listaServicii;
            listaServicii = nullptr;
        }*/
    }
    /* constructorul de copiere */
    Salon (const Salon& altul)
    {
        codUnicSalon = altul.codUnicSalon;
        judet = altul.judet;
        localitate = altul.localitate;
        strada = altul.strada;
        numar = altul.numar;
        numarContact = altul.numarContact;
        listaServicii = altul.listaServicii;
    }
    /* constructor partial 1: doar cu detaliile despre adresa */
    /// asta s-ar putea folosi in ideea in care se gaseste o locatie noua unde inca nu s-a infiintat un salon
    Salon(string judet, string localitate, string strada, string numar)
    {
        this->judet = judet;
        this->localitate = localitate;
        this->strada = strada;
        this->numar = numar;
        numarContact = "nespecificat";
        codUnicSalon = "inexistent";
    }
    void afiseaza(ostream& out) const;
    Salon citeste(istream& in);
    /* constructor partial 2: cu toate detaliile in afara de adresa */
    /// asta s-ar folosi daca s-ar face un salon mobil, care nu are o adresa fixa
    Salon (string codUnicSalon, string numarContact, vector<Serviciu> listaServicii)
    {
        this->codUnicSalon = codUnicSalon;
        this->numarContact = numarContact;
        this->listaServicii = listaServicii;
        judet = "nespecificat";
        localitate = "nespecificat";
        strada = "nespecificat";
        numar = "0";
    }
    /* getteri si setteri */
    string getCodUnicSalon() const
    {
        return codUnicSalon;
    }
    void setCodUnicSalon(const string& cod)
    {
        this->codUnicSalon = cod;
    }
    string getJudet() const
    {
        return judet;
    }
    string getLocalitate() const
    {
        return localitate;
    }
    string getStrada() const
    {
        return strada;
    }
    string getNumar() const
    {
        return numar;
    }
    static Salon citesteent(ifstream& in);
    void adaugaServiciu(const Serviciu& serviciu)
    {
        listaServicii.push_back(serviciu);
    }
    bool stergeServiciu(const string& denumire)
    {
        auto it = remove_if(listaServicii.begin(), listaServicii.end(), [&](const Serviciu& s)
        {
            return s.getDenumire() == denumire;
        });

        if (it != listaServicii.end())
        {
            listaServicii.erase(it, listaServicii.end());
            return true;
        }
        return false;
    }
    /* supraincarcarea operatorului = */
    Salon& operator= (const Salon& altul)
    {
        if (this != &altul)
        {
            codUnicSalon = altul.codUnicSalon;
            judet = altul.judet;
            localitate = altul.localitate;
            strada = altul.strada;
            numar = altul.numar;
            numarContact = altul.numarContact;
            listaServicii = altul.listaServicii;
        }
        return *this;
    }
    /// metoda de verificare a numarului de telefon
    bool TelefonEsteCorect (string tel)
    {
        regex pattern("^07\\d{8}$");
        return regex_match (tel, pattern);
    }
    friend istream& operator>> (istream& CIN, Salon& Entitate)
    {
        cout << "Judetul: ";
        getline(CIN, Entitate.judet);
        while (regex_match(Entitate.judet, regex("^[A-Z][a-zA-Z]*(?:-[A-Z][a-zA-Z]*)*$")) == false)
        {
            cout << "Judetul pe care l-ati introdus nu este valid! Folositi scrierea corecta (ex: Arad, Cluj-Napoca)!" << endl;
            cout << "Reintroduceti judetul: ";
            getline(CIN, Entitate.judet);
        }
        cout << "Localitatea: ";
        getline(CIN, Entitate.localitate);
        while (regex_match(Entitate.localitate, regex("^[A-Z][a-zA-Z]*(?:-[A-Z][a-zA-Z]*)*(?:\\s[0-9]+\\s[A-Z][a-zA-Z]*(?:-[A-Z][a-zA-Z]*)*|\\s[A-Z][a-zA-Z]*(?:-[A-Z][a-zA-Z]*)*)?$")) == false && Entitate.localitate != "Sector 1" && Entitate.localitate != "Sector 2" && Entitate.localitate != "Sector 3" && Entitate.localitate != "Sector 4" && Entitate.localitate != "Sector 5" && Entitate.localitate != "Sector 6")
        {
            cout << "Localitatea pe care ati introdus-o nu este valida! Folositi scrierea corecta (ex: Mogosoaia)!" << endl;
            cout << "Reintroduceti localitate: ";
            getline(CIN, Entitate.localitate);
        }
        cout << "Strada: ";
        getline(CIN, Entitate.strada);
        while (regex_match(Entitate.strada, regex("^(?:[A-Z][a-zA-Z]*\\s)?(?:\\d+\\s)?[A-Z][a-zA-Z]*(?:\\s[a-zA-Z]+)*(?:-[A-Z][a-zA-Z]*)*$")) == false)
        {
            cout << "Strada pe care ati introdus-o nu este valida! Folositi scrierea corecta (ex: Calea Victoriei, Bulevardul Aviatorilor)!" << endl;
            cout << "Reintroduceti strada: ";
            getline(CIN, Entitate.strada);
        }
        cout << "Numarul: ";
        getline(CIN, Entitate.numar);
        while (regex_match(Entitate.numar, regex("^[1-9][0-9]*$")) == false)
        {
            cout << "Numarul pe care l-ati introdus nu este valid! Introduceti un numar natural!" << endl;
            cout << "Reintroduceti numarul: ";
            getline(CIN, Entitate.numar);
        }
        cout << "Numarul de contact (07xxxxxxxx): ";
        getline(CIN, Entitate.numarContact);
        /// verificare numar de telefon valid (format 07xxxxxxxx)
        while (!Entitate.TelefonEsteCorect(Entitate.numarContact))
        {
            cout << "Numarul de telefon pe care l-ati introdus este gresit! Respectati, va rugam, formatul 07xxxxxxxx!" << endl;
            cout << "Reintroduceti numarul: ";
            getline(CIN, Entitate.numarContact);
        }
        cout << "Numarul de servicii: ";
        int n;
        while (!(CIN >> n) || n<=0)
        {
            cout << "Numarul pe care l-ati introdus este invalid!" << endl;
            cout << "Reintroduceti numarul: ";
            CIN.clear();
            CIN.ignore(1000, '\n');
        }
        CIN.get();
        Entitate.listaServicii.clear();
        for (int i=0; i<n; i++)
        {
            Serviciu serv;
            cout<< endl;
            cout << "Serviciul numarul " << i+1 <<": " << endl;
            CIN >> serv;
            Entitate.listaServicii.push_back(serv);
        }
        cout << "Salonul a fost inregistrat in sistem!" << endl;
        cout << "-----------------------------------------" << endl;
        cout << endl;
        return CIN;
    }
    /* supraincarcarea operatorului de afisare */
    friend ostream& operator<< (ostream& COUT, const Salon& Entitate)
    {
        COUT << "---------------INTEROGARE----------------" << endl;
        COUT << "--- Informatii despre salon ---" << endl;
        COUT << "Codul unic: " << Entitate.codUnicSalon << endl;
        COUT << "Adresa : (judet) " << Entitate.judet << endl;
        COUT << "         (localitate) " << Entitate.localitate << endl;
        COUT << "         (strada) " << Entitate.strada << endl;
        COUT << "         (numar) " << Entitate.numar << endl;
        COUT << "Numarul de telefon: " << Entitate.numarContact << endl;
        COUT << "Servicii prestate: " << endl;
        for (const auto& serv : Entitate.listaServicii)
        {
            cout << serv;
        }
        COUT << "-----------------------------------------" << endl;
        return COUT;
    }
};
/// clasa Persoana = clasa 3
class Persoana
{
protected:
    string nume;
    string prenume;
    string dataNasterii;
    string numarTelefon;
public:
    /* constructorul cu toti parametrrii */
    Persoana(string nume, string prenume, string dataNasterii, string numarTelefon) {
        this-> nume = nume;
        this->prenume = prenume;
        this->dataNasterii = dataNasterii;
        this->numarTelefon = numarTelefon;
    }
    /* constructorul fara parametri */
    Persoana()
    {
        nume = "nespecificat";
        prenume = "nespecificat";
        dataNasterii = "nespecificat";
        numarTelefon = "nespecificat";
    }
    /* constructorul de copiere */
    Persoana(const Persoana& other)
    {
        this->nume = other.nume;
        this->prenume = other.prenume;
        this->dataNasterii = other.dataNasterii;
        this->numarTelefon = other.numarTelefon;
    }
    /* getteri si setteri */
    string getNume() const
    {
        return nume;
    }
    string getPrenume() const
    {
        return prenume;
    }
    string getDataNasterii() const
    {
        return dataNasterii;
    }
    string getTelefon() const
    {
        return numarTelefon;
    }
    virtual ~Persoana() {}
    virtual void afiseazaProfil() const = 0;
};
/// clasa client = clasa 4
/// Clientul este o persoana care are dreptul sa faca programari, dar nu sa introduca servicii in sistem.
class Client : virtual public Persoana
{
    protected:
        string preferinte;
    public:
    bool operator<(const Client& alt) const {
        return tie(nume, prenume, numarTelefon) < tie(alt.nume, alt.prenume, alt.numarTelefon);
    }
        /* constructorul cu toti parametrii e acelasi ca in clasa Persoana */
        Client(string nume = "Anonim", string prenume = "Anonim", string dataNasterii = "", string numarTelefon = "07xxxxxxxx", string preferinte = "-")
            : Persoana(nume, prenume, dataNasterii, numarTelefon), preferinte(preferinte) {}

        void afiseazaClient() const
        {
            cout << "Client: " << nume << " " << prenume << " | Preferinte: " << preferinte << endl;
        }
    void afiseazaProfil() const override {
    cout << "(CLIENT) " << getNume() << " " << getPrenume()<< " | Telefon: " << getTelefon()<< " | Preferinte: " << preferinte << endl;
}
};
void validareNume(string nume) {
    while (regex_match(nume, regex("^[A-Z][a-zA-Z]*(?: [A-Z][a-zA-Z]*)*$")) == false)
        {
            cout << "Numele pe care l-ati introdus nu este valid! Folositi scrierea corecta (ex: Popescu, Gheorghe)!" << endl;
            cout << "Reintroduceti numele: ";
            getline(cin, nume);
        }
}
void validarePrenume(string nume) {
    while (regex_match(nume, regex("^[A-Z][a-zA-Z]*(?: [A-Z][a-zA-Z]*)*$")) == false)
        {
            cout << "Prenumele pe care l-ati introdus nu este valid! Folositi scrierea corecta (ex: Ioana, Alexandru-Bogdan)!" << endl;
            cout << "Reintroduceti prenumele: ";
            getline(cin, nume);
        }
}
class ManagerClienti {
private:
    set<Client> listaClienti;
public:
    void adaugaClient(const Client& c) {
        listaClienti.insert(c);
    }
    void adaugaClient() {
        string nume, prenume, dataNasterii, telefon, preferinte;

        cout << "Introduceti datele clientului:\n";
        cout << "Nume: ";
        getline(cin, nume);
        while (regex_match(nume, regex("^[A-Z][a-zA-Z]*(?: [A-Z][a-zA-Z]*)*$")) == false)
        {
            cout << "Numele pe care l-ati introdus nu este valid! Folositi scrierea corecta (ex: Popescu, Gheorghe)!" << endl;
            cout << "Reintroduceti numele: ";
            getline(cin, nume);
        }
        cout << "Prenume: ";
        getline(cin, prenume);
        while (regex_match(prenume, regex("^[A-Z][a-zA-Z]*(?: [A-Z][a-zA-Z]*)*$")) == false)
            {
                cout << "Prenumele pe care l-ati introdus nu este valid! Folositi scrierea corecta (ex: Ioana, Alexandru-Bogdan)!" << endl;
                cout << "Reintroduceti prenumele: ";
                getline(cin, prenume);
            }
        cout << "Data nasterii (dd.mm.yyyy): ";
        getline(cin, dataNasterii);
        while (!regex_match(dataNasterii, regex("^(0[1-9]|[12][0-9]|3[01])\\.(0[1-9]|1[0-2])\\.(19[0-9]{2}|20[0-9]{2})$"))) {
            cout << "Data invalida! Reintroduceti (dd.mm.yyyy): ";
            getline(cin, dataNasterii);
        }

        cout << "Telefon (07xxxxxxxx): ";
        getline(cin, telefon);
        while (!regex_match(telefon, regex("^07\\d{8}$"))) {
            cout << "Numar invalid! Reintroduceti: ";
            getline(cin, telefon);
        }

        cout << "Preferinte (optional): ";
        getline(cin, preferinte);

        Client c(nume, prenume, dataNasterii, telefon, preferinte);
        listaClienti.insert(c);
        cout << "Clientul a fost adaugat cu succes!" << endl;
    }
    void afiseazaTotiClientii() const {
        if (listaClienti.empty()) {
            cout << "Nu exista clienti inregistrati." << endl;
            return;
        }
        for (const auto& c : listaClienti) {
            c.afiseazaClient();
        }
    }
    void stergeClient(const string& nume, const string& prenume) {
        for (auto it = listaClienti.begin(); it != listaClienti.end(); ++it) {
            if (it->getNume() == nume && it->getPrenume() == prenume) {
                listaClienti.erase(it);
                cout << "Clientul a fost sters." << endl;
                return;
            }
        }
        cout << "Clientul nu a fost gasit!" << endl;
    }
    const set<Client>& getListaClienti() const {
        return listaClienti;
    }
};
/// clasa Angajat = clasa 5
class Angajat : virtual public Persoana
{
private:
    string functie;
    int aniExperienta;
    string codSalonLaCareLucreaza;
    int numarServicii;
    string *listaServicii;
public:
    /* constructorul cu toti parametrii */
    Angajat(string nume, string prenume, string dataNasterii, string functie, int aniExperienta, string codSalonLaCareLucreaza, int numarServicii, string* lista, string numarTelefon)
        : Persoana(nume, prenume, dataNasterii, numarTelefon)
    {
        this->functie = functie;
        this->aniExperienta = aniExperienta;
        this->codSalonLaCareLucreaza = codSalonLaCareLucreaza;
        this->numarServicii = numarServicii;
        listaServicii = new string [numarServicii];
        for (int i = 0; i < numarServicii; i++)
        {
            listaServicii[i] = lista[i];
        }
    }
    /* constructorul fara parametri */
    Angajat() : Persoana()
    {
        functie = "nespecificat";
        aniExperienta = -1;
        codSalonLaCareLucreaza = "nespecificat";
        numarServicii = 0;
        listaServicii = nullptr;
    }
    /* destructorul */
    ~Angajat()
    {
        if (listaServicii != nullptr)
        {
            delete[] listaServicii;
            listaServicii = nullptr;
        }
    }
    /* constructorul de copiere */
    Angajat(const Angajat& altul) : Persoana(altul)
    {
        functie = altul.functie;
        aniExperienta = altul.aniExperienta;
        codSalonLaCareLucreaza = altul.codSalonLaCareLucreaza;
        numarServicii = altul.numarServicii;

        if (altul.listaServicii != nullptr)
        {
            listaServicii = new string[numarServicii];
            for (int i = 0; i < numarServicii; i++)
            {
                listaServicii[i] = altul.listaServicii[i];
            }
        }
        else
        {
            listaServicii = nullptr;
        }
    }
    void afiseazaProfil() const override {
        cout << "(ANGAJAT) " << getNume() << " " << getPrenume()<< " | Telefon: " << getTelefon()<< " | Functie: " << functie<< " | Cod salon: " << codSalonLaCareLucreaza<< " | Experienta: " << aniExperienta << " ani" << endl;
    }
    Angajat citeste(istream& in);
    void afiseaza(ostream& out) const;
    /* constructor partial 1: cu toate datele in afara de scodul salonului */
    /// s-ar putea folosi pentru un potential angajat, care inca nu profeseaza la salon
    Angajat(string nume, string prenume, string dataNasterii, string functie, int aniExperienta, int numarServicii, string* lista, string numarTelefon) : Persoana(nume, prenume, dataNasterii, numarTelefon)  // apelăm constructorul Persoana
    {
        this->functie = functie;
        this->aniExperienta = aniExperienta;
        this->numarServicii = numarServicii;
        codSalonLaCareLucreaza = "nespecificat";

        listaServicii = new string[numarServicii];
        for (int i = 0; i < numarServicii; i++)
        {
            listaServicii[i] = lista[i];
        }
    }

    /* constructor partial 2 : functie si servicii*/
    /// s-ar putea folosi in ideea in care se cauta persoana care sa ocupe postul
    Angajat(string functie, int numarServicii, string* lista, string codSalonLaCareLucreaza): Persoana()
    {
        this->functie = functie;
        this->numarServicii = numarServicii;
        this->codSalonLaCareLucreaza = codSalonLaCareLucreaza;

        listaServicii = new string[numarServicii];
        for (int i = 0; i < numarServicii; i++)
        {
            listaServicii[i] = lista[i];
        }

        aniExperienta = -1;
    }
    /// metoda pentru validarea datei
    bool VarstaBuna(string data)
    {
        int zi, luna, an;
        sscanf(data.c_str(), "%d.%d.%d", &zi, &luna, &an);
        time_t t = time(0);
        tm* now = localtime(&t);
        int anCurent = now->tm_year + 1900;
        int lunaCurenta = now->tm_mon + 1;
        int ziCurenta = now->tm_mday;
        int varsta = anCurent - an;
        if (luna > lunaCurenta || (luna == lunaCurenta && zi > ziCurenta))
            varsta --;
        return (varsta >= 18 && varsta <=70);
    }
    /* supraincarcarea operatorului = */
    Angajat& operator= (const Angajat& altul)
    {
        if (this != &altul)
        {
            nume = altul.nume;
            prenume = altul.prenume;
            dataNasterii = altul.dataNasterii;
            aniExperienta = altul.aniExperienta;
            functie = altul.functie;
            codSalonLaCareLucreaza = altul.codSalonLaCareLucreaza;
            numarTelefon = altul.numarTelefon;
            numarServicii = altul.numarServicii;
            if (listaServicii != nullptr)
            {
                delete[] listaServicii;
                listaServicii = nullptr;
            }
            if (altul.listaServicii != nullptr)
            {
                listaServicii = new string [numarServicii];
                for (int i=0; i<numarServicii; i++)
                {
                    listaServicii[i] = altul.listaServicii[i];
                }
            }
            else
                listaServicii = nullptr;
        }
        return *this;
    }
    /* getteri si setteri */
    string getCodSalon() const
    {
        return codSalonLaCareLucreaza;
    }
    string getNume() const
    {
        return  Persoana::getNume();
    }
    string getPrenume() const
    {
        return Persoana::getPrenume();
    }
    string getFunctie() const
    {
        return functie;
    }
    int getAniExperienta() const
    {
        return aniExperienta;
    }
    string getDataNasterii() const
    {
        return Persoana::getDataNasterii();
    }
    string getTelefon() const
    {
        return Persoana::getTelefon();
    }
    void setSalon(const string& cod)
    {
        this->codSalonLaCareLucreaza = cod;
    }
    int getNumarServicii() const
    {
        return numarServicii;
    }
    string* getListaServicii() const
    {
        return listaServicii;
    }
    void setListaServicii(int numar, const vector<string>& servicii)
    {
        if (listaServicii != nullptr)
        {
            delete[] listaServicii;
        }

        numarServicii = numar;
        listaServicii = new string[numarServicii];
        for (int i = 0; i < numarServicii; ++i)
        {
            listaServicii[i] = servicii[i];
        }
    }
    static Angajat citesteent(ifstream& in);
// Setter pentru a reseta complet serviciile
    void resetServicii()
    {
        if (listaServicii != nullptr)
        {
            delete[] listaServicii;
            listaServicii = nullptr;
        }
        numarServicii = 0;
    }
    // bool CodEsteCorect(string cod) {
    //     regex pattern("^\\d{3}$");
    //     return regex_match (cod, pattern);
    // }
    bool TelefonEsteCorect (string tel)
    {
        regex pattern("^07\\d{8}$");
        return regex_match (tel, pattern);
    }
    /* supraincarcarea operatorului de citire */
    friend istream& operator>> (istream& CIN, Angajat& Entitate)
    {
        cout << "Numele (de familie): ";
        getline(CIN, Entitate.nume);
        while (regex_match(Entitate.nume, regex("^[A-Z][a-z]*$")) == false)
        {
            cout << "Numele pe care l-ati introdus nu este valid! Folositi scrierea corecta (ex: Popescu)!" << endl;
            cout << "Reintroduceti numele: ";
            getline(CIN, Entitate.nume);
        }
        cout << "Prenumele: ";
        getline(CIN, Entitate.prenume);
        while (regex_match(Entitate.prenume, regex("^[A-Z][a-zA-Z]*(?: [A-Z][a-zA-Z]*)*$")) == false)
        {
            cout << "Prenumele pe care l-ati introdus nu este valid! Folositi scrierea corecta (ex: Ion, Ana-Maria)!" << endl;
            cout << "Reintroduceti prenumele: ";
            getline(CIN, Entitate.prenume);
        }
        cout << "Data nasterii: ";
        getline(CIN, Entitate.dataNasterii);
        while (regex_match(Entitate.dataNasterii, regex("^(0[1-9]|[12][0-9]|3[01])\\.(0[1-9]|1[0-2])\\.(19[0-9]{2}|2[0-9]{3})$")) == false || Entitate.VarstaBuna(Entitate.dataNasterii) == false)
        {
            if (regex_match(Entitate.dataNasterii, regex("^(0[1-9]|[12][0-9]|3[01])\\.(0[1-9]|1[0-2])\\.(19[0-9]{2}|2[0-9]{3})$")) == false)
            {
                cout << "Data pe care ati introdus-o nu are formatul corect, zz.ll.aaaa (ex: 01.02.2023)." << endl;
            }
            else if (Entitate.VarstaBuna(Entitate.dataNasterii) == false)
            {
                cout << "Angajatul nu se incadreaza in limita de varsta, deci nu poate fi introdus in sistem." << endl;
            }
            cout << "Reintroduceti data: ";
            getline(CIN, Entitate.dataNasterii);
        }
        cout << "Functia/ Postul ocupat (alegeti o varianta dintre \"Hair-Stylist\", \"Barber\", \"Nail Artist \" si \"Cosmetician\": " << endl;
        getline(CIN, Entitate.functie);
        while (functieCompatibilitati.find(Entitate.functie) == functieCompatibilitati.end())
        {
            cout << "Functia pe care ati introdus-o nu este recunoscuta." << endl;
            cout << "Reintroduceti functia: ";
            getline(CIN, Entitate.functie);
        }
        cout << "Ani de experienta in domeniu: ";
        CIN >> Entitate.aniExperienta;
        while (Entitate.aniExperienta < 0)
        {
            cout << "Nu se poate introduce un numar negativ ca ani de experienta!" << endl;
            cout << "Reintroduceti numarul de ani de experienta in domeniu: ";
            CIN >> Entitate.aniExperienta;
        }
        CIN.ignore();
        cout << "Numarul de telefon (07xxxxxxxx): ";
        getline(CIN, Entitate.numarTelefon);
        /// verificare numar de telefon valid (format 07xxxxxxxx)
        while (!Entitate.TelefonEsteCorect(Entitate.numarTelefon))
        {
            cout << "Numarul de telefon pe care l-ati introdus este gresit! Respectati, va rugam, formatul 07xxxxxxxx!" << endl;
            cout << "Reintroduceti numarul: ";
            getline(CIN, Entitate.numarTelefon);
        }
        cout << "Numarul de servicii pe care le poate realiza angajatul: ";
        while (!(CIN >> Entitate.numarServicii) || Entitate.numarServicii == 0)
        {
            CIN.clear();
            CIN.ignore(1000, '\n');
            cout << "Numarul de servicii nu este valid! Introduceti un numar natural strict pozitiv!" << endl;
            cout << "Reintroduceti numarul: ";
        }
        if (Entitate.listaServicii != nullptr)
            delete[] Entitate.listaServicii;
        Entitate.listaServicii = new string[Entitate.numarServicii];
        for (int j=0; j<Entitate.numarServicii; j++)
        {
            getline(CIN, Entitate.listaServicii[j]);
            cout << "Alegeti un serviciu din lista aceasta: ";
            for (int i=0; i<functieCompatibilitati[Entitate.functie].size() - 1; i++)
                cout << " \"" << functieCompatibilitati[Entitate.functie][i] << "\", ";
            cout << "\"" << functieCompatibilitati[Entitate.functie][functieCompatibilitati[Entitate.functie].size() - 1] << "\"" << endl;
            cout << endl;
            cout << "Introduceti denumirea seriviciului " << j+1 << ": ";
            getline(CIN, Entitate.listaServicii[j]);
            while (find(functieCompatibilitati[Entitate.functie].begin(), functieCompatibilitati[Entitate.functie].end(), Entitate.listaServicii[j]) == functieCompatibilitati[Entitate.functie].end())
            {
                cout << "Serviciul nu a fost recunoscut! Va rugam sa alegeti unul din lista afisata mai sus!" << endl;
                cout << "Reinttroduceti serviciul: ";
                getline(CIN, Entitate.listaServicii[j]);
            }
        }
        cout << "Angajatul a fost inregistrat in sistem!" << endl;
        cout << "-----------------------------------------" << endl;
        cout << endl;
        return CIN;
    }

    /* supraincarcarea operatorului de afisare */
    friend ostream& operator<< (ostream& COUT, const Angajat& Entitate)
    {
        COUT << "---------------INTEROGARE----------------" << endl;
        COUT << "--- Informatii despre angajat ---" << endl;
        COUT << "Numele si prenumele: " << Entitate.nume << " " << Entitate.prenume << endl;
        COUT << "Data nasterii: " << Entitate.dataNasterii << endl;
        COUT << "Functie: " << Entitate.functie << endl;
        COUT << "Ani de experienta: " << Entitate.aniExperienta << endl;
        COUT << "Codul unic al salonului la care lucreaza: " << Entitate.codSalonLaCareLucreaza << endl;
        /*COUT << "Adresa : (judet) " << Entitate.judet << endl;
        COUT << "         (localitate) " << Entitate.localitate << endl;
        COUT << "         (strada) " << Entitate.strada << endl;
        COUT << "         (numar) " << Entitate.numar << endl;*/
        COUT << "Numarul de telefon: " << Entitate.numarTelefon << endl;
        COUT << "Servicii prestate: " << endl;
        for (int i=0; i<Entitate.numarServicii; i++)
        {
            COUT <<"    " << i+1 << ") " << Entitate.listaServicii[i] << endl;
        }
        COUT << "-----------------------------------------" << endl;
        return COUT;
    }
};
class ManagerSalon;
class ManagerAngajati
{
private:
    vector <Angajat> listaAngajati;;
public:
    const vector<Angajat>& getListaAngajati() const {
        return listaAngajati;
    }
    void adauga( const Angajat& angajat, const ManagerSalon& managerSalon)
    {
        listaAngajati.push_back(angajat);
    }
    void adaugaAngajat(const ManagerSalon& managerSalon);
    void adaugaAngajat(const ManagerSalon& managerSalon, const Angajat& angajat)
    {
        listaAngajati.push_back(angajat);
    }
    void actualizeazaAngajatiDupaStergereServiciu(const string& codSalon, const string& denumireServiciu);

    bool existaAngajatCompatibil(const string& codSalon, const string& postCautat) const
    {
        for (const auto& ang : listaAngajati)
        {
            if (ang.getCodSalon() == codSalon && ang.getFunctie() == postCautat)
            {
                return true;
            }
        }
        return false;
    }
    void afiseazaAngajat(const ManagerSalon& managerSalon, const string& nume, const string& prenume) const;
    void afiseazaTotiAngajatii() const
    {
        for (const auto& a : listaAngajati)
        {
            cout << a << endl;
        }
    }
    void afiseazaAngajatiidinJudet(const ManagerSalon& managerSalon, const string& judet) const;
    void afiseazaAngajatiDinSalon(const string& codSalon) const
    {
        bool gasit = false;
        for (const auto& a : listaAngajati)
        {
            if (a.getCodSalon() == codSalon)
            {
                cout << a << endl;
                gasit = true;
            }
        }
        if (!gasit)
        {
            cout << "Nu exista angajati care sa lucreze in salonul cu codul " << codSalon << "." << endl;
        }
    }
    void stergeAngajat(const string& nume, const string& prenume)
    {
        for (auto it = listaAngajati.begin(); it != listaAngajati.end(); ++it)
        {
            if (it->getNume() == nume && it->getPrenume() == prenume)
            {
                listaAngajati.erase(it);
                cout << "Angajatul " << nume << " " << prenume << " a fost sters din sistem." << endl;
                return;
            }
        }
        cout << "Nu a fost gasit niciun angajat cu acest nume." << endl;
    }
    void updateCodSalonDupaStergere(const string& codSalon)
    {
        for (auto& ang : listaAngajati)
        {
            if (ang.getCodSalon() == codSalon)
            {
                ang.setSalon("neatribuit");
            }
        }
    }
};
class ManagerSalon
{
private:
    vector<Salon> listaSaloane;
public:
    const vector<Salon>& getListaSaloane() const {
        return listaSaloane;
    }
    bool existaCodSalon(const string& cod) const
    {
        for (const Salon& s : listaSaloane)
        {
            if (s.getCodUnicSalon() == cod)
                return true;
        }
        return false;
    }
    void adaugaserviciuInSalon(const ManagerAngajati& managerAngajati)
    {
        string cod;
        cout << "Introduceti codul salonului: ";
        getline(cin, cod);
        while (!regex_match(cod, regex("\\d{3}$")) || !existaCodSalon(cod))
        {
            if (!regex_match(cod, regex("\\d{3}$")))
            {
                cout << "Codul pe care l-ati introdus este invalid! Introduceti, va rugam, un sir de 3 cifre!" << endl;
            }
            else
                cout << "Acest cod nu are atribuit niciun salon." << endl;
            cout << "Reintroduceti codul: ";
            getline(cin, cod);
        }
        for (Salon& s : listaSaloane)
        {
            if (s.getCodUnicSalon() == cod)
            {
                Serviciu serviciuNou;
                cin >> serviciuNou;
                if (!managerAngajati.existaAngajatCompatibil(cod, serviciuNou.getPostCompatibil()))
                {
                    cout << "Nu exista niciun angajat in acest salon care sa poata presta serviciul \""
                         << serviciuNou.getDenumire() << "\"." << endl;
                    return;
                }
                s.adaugaServiciu(serviciuNou);
                cout << "Serviciul a fost adaugat cu succes!" << endl;
                return;
            }
        }
    }
    void stergeServiciuDinSalon(ManagerAngajati& managerAngajati)
    {
        string cod, denumire;
        cout << "Scrieti codul salonului de la care vreti sa elimin un serviciu:" <<endl;
        getline(cin, cod);
        while (!regex_match(cod, regex("\\d{3}$")) || !existaCodSalon(cod))
        {
            if (!regex_match(cod, regex("\\d{3}$")))
            {
                cout << "Codul pe care l-ati introdus este invalid! Introduceti, va rugam, un sir de 3 cifre!" << endl;
            }
            else
                cout << "Acest cod nu are atribuit niciun salon." << endl;
            cout << "Reintroduceti codul: ";
            getline(cin, cod);
        }
        cout << "introduceti denumirea servicilui de sters: ";
        getline(cin, denumire);
        for (Salon& s : listaSaloane)
        {
            if (s.getCodUnicSalon() == cod)
            {
                if (s.stergeServiciu(denumire))
                {
                    cout << "Serviciul a fost sters cu succes!" << endl;
                }
                else
                {
                    cout << "Serviciul nu a fost gasit!" << endl;
                    return;
                }
            }
        }
        managerAngajati.actualizeazaAngajatiDupaStergereServiciu(cod, denumire);
        return;
    }
    void adaugaSalon()
    {
        Salon s;
        string cod;
        cout << "---------------INTRODUCERE---------------" << endl;
        cout << "Introduceti informatii despre SALON: " << endl;
        cout << "Codul unic al salonului (format din 3 cifre): ";
        getline(cin, cod);
        while (!regex_match(cod, regex("\\d{3}$")) || existaCodSalon(cod))
        {
            if (!regex_match(cod, regex("\\d{3}$")))
            {
                cout << "Codul pe care l-ati introdus este invalid! Introduceti, va rugam, un sir de 3 cifre!" << endl;
            }
            else
                cout << "Acest cod ii este deja atribuit unui salon." << endl;
            cout << "Reintroduceti codul: ";
            getline(cin, cod);
        }
        s.setCodUnicSalon(cod);
        cin >> s;
        listaSaloane.push_back(s);
    }
    void adaugaSalon(const Salon& salon)
    {
        listaSaloane.push_back(salon);
    }
    void adauga( const Salon& salon, ManagerAngajati man)
    {
        listaSaloane.push_back(salon);
    }
    /// functie pentru afisarea tuturor saloanelor
    void afiseazaToateSaloanele() const
    {
        for (auto& s : listaSaloane)
        {
            cout << s;
        }
    }
    /// functie pentru cautarea saloanelor dupa oras
    void cautaSalonDupaOras(const string& judet) const
    {
        bool gasit = false;
        for (const Salon& s : listaSaloane)
        {
            if (s.getJudet() == judet)
            {
                cout << s << endl;
                gasit = true;
            }
        }
        if (!gasit)
        {
            cout << "Nu s-au gasit saloane in judetul " << judet << "." << endl;
        }
    }
    /// functie pentru cautarea saloanelor dupa cod cu cout
    void cautaSalonDupaCod(const string& cod) const
    {
        bool gasit = false;
        for (const Salon& s : listaSaloane)
        {
            if (s.getCodUnicSalon() == cod)
            {
                cout << s << endl;
                gasit = true;
            }
        }
        if (gasit == false)
        {
            cout << "Nu s-a gasit niciun salon cu codul " << cod << "." << endl;
        }
    }
    /// functie pentru cautarea saloanelor dupa cod cu return
    const Salon* cautaSalonDupaCodRet(const string& cod) const
    {
        for (const Salon& s : listaSaloane)
        {
            if (s.getCodUnicSalon() == cod)
            {
                return &s;
            }
        }
        return nullptr;
    }
    void stergeSalon(const string& cod, ManagerAngajati& managerAngajati);
};
void ManagerSalon::stergeSalon(const string& cod, ManagerAngajati& managerAngajati)
{
    for (auto it = listaSaloane.begin(); it != listaSaloane.end(); ++it)
    {
        if (it->getCodUnicSalon() == cod)
        {
            listaSaloane.erase(it);
            managerAngajati.updateCodSalonDupaStergere(cod);
            cout << "Salonul cu codul " << cod << " a fost sters, iar angajatii asociati au fost setati cu cod 'neatribuit'." << endl;
            return;
        }
    }
    cout << "Nu s-a gasit niciun salon cu codul " << cod << "." << endl;
}
void ManagerAngajati::adaugaAngajat(const ManagerSalon& managerSalon)
{
    Angajat a;
    string cod;
    cout << "---------------INTRODUCERE---------------" << endl;
    cout << "Introduceti informatii despre ANGAJAT: " << endl;
    cout << "Codul unic al salonului (format din 3 cifre): ";
    getline(cin, cod);
    while (!regex_match(cod, regex("\\d{3}$")) || !managerSalon.existaCodSalon(cod))
    {
        if (!regex_match(cod, regex("\\d{3}$")))
        {
            cout << "Codul pe care l-ati introdus este invalid! Introduceti, va rugam, un sir de 3 cifre!" << endl;
        }
        else
            cout << "Codul pe care l-ati introdus nu ii este atribuit niciunui salon." << endl;
        cout << "Reintroduceti codul: ";
        getline(cin, cod);
    }
    a.setSalon(cod);
    cin >> a;
    listaAngajati.push_back(a);
}
void ManagerAngajati::afiseazaAngajat(const ManagerSalon& managerSalon, const string& nume, const string& prenume) const
{
    bool verif_exist = false;
    for (const Angajat& ang : listaAngajati)
    {
        if (ang.getNume() == nume && ang.getPrenume() == prenume)
        {
            verif_exist = true;
            cout << ang << endl;
            /// caut salonul dupa cod ca sa pun locatia
            const Salon* salon = managerSalon.cautaSalonDupaCodRet(ang.getCodSalon());
            if (salon != nullptr)
            {
                cout << " Adresa salonului la care lucreaza: (judet) " << salon->getJudet() << ", (localitate) " << salon->getLocalitate() << ", (strada) " << salon->getStrada() << ", (numar) " << salon->getNumar() << endl;
                return;
            }
        }
    }
    if (verif_exist==false)
    {
        cout << "Nu a fost gasit niciun angajat cu numele si prenumele pe care le-ati introdus!" << endl;
    }
}
void ManagerAngajati::afiseazaAngajatiidinJudet(const ManagerSalon& managerSalon, const string& judet) const
{
    bool gasit = false;
    for (const auto& a : listaAngajati)
    {
        const Salon* salon = managerSalon.cautaSalonDupaCodRet(a.getCodSalon());
        if (salon && salon->getJudet() == judet)
        {
            cout << a << endl;
            gasit =true;
        }
    }
    if (!gasit)
        cout << "Nu exista angajati care sa lucreze in judetul " << judet << "." << endl;
}
void ManagerAngajati::actualizeazaAngajatiDupaStergereServiciu(const string& codSalon, const string& denumireServiciu)
{
    for (auto& ang : listaAngajati)
    {
        if (ang.getCodSalon() == codSalon)
        {
            vector<string> serviciiActualizate;

            for (int i = 0; i < ang.getNumarServicii(); ++i)
            {
                if (ang.getListaServicii()[i] != denumireServiciu)
                {
                    serviciiActualizate.push_back(ang.getListaServicii()[i]);
                }
            }

            // Eliberăm memoria veche
            if (ang.getListaServicii() != nullptr)
            {
                delete[] ang.getListaServicii();
            }

            int nrServicii = serviciiActualizate.size();

            // Dacă nu mai are servicii, îl dezactivăm
            if (nrServicii == 0)
            {
                ang.setSalon("neatribuit");

                // Setăm la nullptr listaServicii și numarServicii
                ang.resetServicii();
                cout << "Angajatul " << ang.getNume() << " " << ang.getPrenume() << " nu mai are servicii si a fost dezangajat." << endl;
            }
            else
            {
                ang.setListaServicii(nrServicii, serviciiActualizate);
            }
        }
    }
}
/// asta verifica doar sintaxa, majuscula etc, nu si existenta in sistem
bool EsteInIntervalDeTreiLuni(const string& data_programare) {
    int zi, luna, an;
    if (sscanf(data_programare.c_str(), "%d.%d.%d", &zi, &luna, &an) != 3)
        return false;
    // data la care se face programarea (data curenta)
    time_t now = time(0);
    tm* current = localtime(&now);
    tm dataProg = {};
    dataProg.tm_mday = zi;
    dataProg.tm_mon = luna - 1; // luni [0-11]
    dataProg.tm_year = an - 1900;

    time_t timpProgramare = mktime(&dataProg);
    if (timpProgramare == -1)
        return false;

    double diff_sec = difftime(timpProgramare, now); /// diferenta in secunde
    int zile = diff_sec / (60 * 60 * 24);
    // restrictionez programarile la maxim 3 luni de la momentul actual
    return zile >= 0 && zile <= 93;
}
/// clasa Programae, cu atributele data_programare, Client, Angajat
/// fac metode pentru afisarea programarilor cu toti parametrii de la serviciu, cu locatia de la salon si cu numele, prenumele, titlul angajatului
class Programare {
private:
    Client client;
    Angajat angajat;
    Serviciu serviciu;
    string data_programare;
    string ora_programare;
public:
    /* constructorul cu toti parametrii */
    Programare(Client client, Angajat angajat, Serviciu serviciu, string data, string ora) : client(client), angajat(angajat), serviciu(serviciu), data_programare(data), ora_programare(ora) {} /// asa se scrie prescurtat
    /* constructorul fara parametri */
    Programare() {
        data_programare = "nespecificat";
        ora_programare = "nespecificat";
        /// partea compusa a clasei o sa apeleze constructorul default din clasa continuta
    }
    /* constructorul de copiere */
    Programare(const Programare& altul){
        this->client = altul.client;
        this->angajat = altul.angajat;
        this->serviciu = altul.serviciu;
        this->data_programare = altul.data_programare;
        this->ora_programare = altul.ora_programare;
    }
    static const Angajat* verificaAngajatExistent(const ManagerAngajati& managerAngajati, const string& nume, const string& prenume) {
            for (const Angajat& a : managerAngajati.getListaAngajati()) {
                if (a.getNume() == nume && a.getPrenume() == prenume) {
                    return &a;
                }
            }
            return nullptr;
        } const
    static Client* verificaClientExistent(const ManagerClienti& managerClienti, const string& nume, const string& prenume) {
        for (const Client& c : managerClienti.getListaClienti()) {
            if (c.getNume() == nume && c.getPrenume() == prenume) {
                return &c;
            }
        }
        return nullptr;
    }
    /* getteri si setteri */
    const Client& getClient() const { return client; }
    const Angajat& getAngajat() const { return angajat; }
    const Serviciu& getServiciu() const { return serviciu; }
    string getData() const { return data_programare; }
    string getOra() const { return ora_programare; }

    /* supraincarcarea operatorului de citire */
    friend istream& operator>> (istream& CIN, Programare& Entitate)
    {
        ManagerAngajati managerAngajati;
        cout << "---------------PROGRAMARE----------------" << endl;
        string numeClient, prenumeClient, numeAngajat, prenumeAngajat;
        cout << "Numele clientului: "; getline(CIN, numeClient);
        validareNume(numeClient);
        cout << "Prenumele clientului: "; getline(CIN, prenumeClient);
        validarePrenume(prenumeClient);
        cout << "Numele angajatului: "; getline(CIN, numeAngajat);
        validareNume(numeClient);
        cout << "Prenumele angajatului: "; getline(CIN, prenumeAngajat);
        validarePrenume(prenumeClient);
        /// verific ca exista angajatul in sistem si afisez lista de servicii pe care le poate oferi
        const Angajat* ang = verificaAngajatExistent(managerAngajati, numeAngajat, prenumeAngajat);
        if (!ang)
            while (!ang)
        {
            cout << "Angajatul nu exista in sistem. Va rugam sa verificati numele introdus." << endl;
            cout << "Reintroduceti numele angajatului: "; getline(CIN, numeAngajat);
            validareNume(numeClient);
            cout << "Reintroduceti prenumele angajatului: "; getline(CIN, prenumeAngajat);
            validarePrenume(prenumeClient);
        }
        else
        {
            Entitate.angajat = *ang;
            cout << "Serviciile disponibile ale angajatului " << ang->getNume() << " " << ang->getPrenume() << ":\n";
            for (int i = 0; i < ang->getNumarServicii(); ++i)
            {
                cout << "  - " << ang->getListaServicii()[i] << endl;
            }
        }
        /// acum trb sa verific ca introduce un serviciu din lista
        string serviciu; bool gasit = false;
        cout << "Alegeti un serviciu din cele afisate anterior." << endl;
        cout << "Serviciul ales: ";
        getline(CIN, serviciu);
        for (int i = 0; i < ang->getNumarServicii(); ++i)
            {
                if (serviciu == ang->getListaServicii()[i])
                    gasit = true;
            }
        while (gasit == false) {
            cout << "Serviciul pe care l-ati introdus nu este valid." << endl;
            cout << "Reintroduceti: ";
            getline(CIN, serviciu);
            for (int i = 0; i < ang->getNumarServicii(); ++i)
            {
                if (serviciu == ang->getListaServicii()[i])
                    gasit == true;
            }
        }
        cout << "Data programarii (dd.mm.yyyy): ";
        getline(CIN, Entitate.data_programare);
        while (!regex_match(Entitate.data_programare, regex("^(0[1-9]|[12][0-9]|3[01])\\.(0[1-9]|1[0-2])\\.(20[0-9]{2})$")) || !EsteInIntervalDeTreiLuni(Entitate.data_programare)) {
            cout << "Data este invalida. Va rugam sa respectati formatul dd.mm.yyyy (ex: 12.02.2025)! Tineti cont ca este permis sa faceti programari la o distanta de maximum 3 luni de acum." << endl;
            getline(CIN, Entitate.data_programare);
        }
        cout << "Ora programarii (hh:mm intre 10:00 si 18:00): ";
        getline(CIN, Entitate.ora_programare);
        while (!regex_match(Entitate.ora_programare, regex("^(1[0-7]:[0-5][0-9]|10:00|11:00|12:00|13:00|14:00|15:00|16:00|17:00|18:00)$"))) {
            cout << "Ora etse invalida! Trebuie sa fie intre 10:00 si 18:00." << endl;
            cout << " Reintroduceti ora (hh:mm): ";
            getline(CIN, Entitate.ora_programare);
        }
        /// acum trebuie sa chem un validator din clasa managerProgramari care sa ma ajute sa verific ca nu mi se suprapun programarile
        cout << "Programarea a fost inregistrata in sistem!" << endl;
        cout << "-----------------------------------------" << endl;
        cout << endl;
        return CIN;
    }
    /* supraincarcarea operatorului de afisare */
    friend ostream& operator<<(ostream& COUT, const Programare& p) {
        COUT << "--------------- PROGRAMARE ---------------" << endl;
        COUT << "Client: " << p.client.getNume() << " " << p.client.getPrenume() << endl;
        COUT << "Angajat: " << p.angajat.getNume() << " " << p.angajat.getPrenume() << endl;
        COUT << "Serviciu: " << p.serviciu.getDenumire() << endl;
        COUT << "Pret: " << p.serviciu.getPret() << " lei" << endl;
        COUT << "Durata: " << p.serviciu.getDurata() << " minute" << endl;
        COUT << "Data: " << p.data_programare << endl;
        COUT << " Ora: " << p.ora_programare << endl;
        return COUT;
    }
    void citesteCuManageri(const ManagerAngajati& managerAngajati, const ManagerClienti& managerClienti);
};
class VIP : public Angajat, public Client
{
private:
    int puncteFidelitate;
public:
    VIP(string nume, string prenume, string dataNasterii, string numarTelefon,
        string functie, int aniExperienta, string codSalon, int numarServicii, string* servicii,
        string preferinte, int puncte)
        : Persoana(nume, prenume, dataNasterii, numarTelefon),  // doar o dată, datorită virtual inheritance
          Angajat(nume, prenume, dataNasterii, functie, aniExperienta, codSalon, numarServicii, servicii, numarTelefon),
          Client(nume, prenume, dataNasterii, numarTelefon, preferinte)
    {
        this->puncteFidelitate = puncte;
    }
    void afiseazaProfil() const override {
        afiseazaVIP();
    }
    int getPuncteFidelitate() const {
        return puncteFidelitate;
    }
    void adaugaPuncteBonus(int puncte) {
        puncteFidelitate += puncte;
    }
    void afiseazaVIP() const
    {
        cout << "--- CLIENT VIP ---" << endl;
        cout << "Nume complet: " << getNume() << " " << getPrenume() << endl;
        cout << "Telefon: " << getTelefon() << endl;
        cout << "Functie: " << getFunctie() << " | Cod salon: " << getCodSalon() << endl;
        cout << "Preferinte client: " << preferinte << endl;
        cout << "Puncte fidelitate: " << puncteFidelitate << endl;
        cout << "-------------------" << endl;
    }
};
class ManagerProgramari {
private:
    list<Programare> listaProgramari;
public:
    void adaugaProgramare(const Programare& p) {
        listaProgramari.push_back(p);
    }
    void adaugaProgramare(ManagerAngajati& managerAngajati,ManagerClienti& managerClienti,ManagerVIP& managerVIP);
    void afiseazaProgramare(const Programare& p, const ManagerSalon& managerSalon) const {
        cout << p;
        string codSalon = p.getAngajat().getCodSalon();
        const Salon* salon = managerSalon.cautaSalonDupaCodRet(codSalon);
        if (salon != nullptr) {
            cout << "Locatie salon: Judet " << salon->getJudet()
                 << ", Localitate " << salon->getLocalitate()
                 << ", Strada " << salon->getStrada()
                 << ", Nr. " << salon->getNumar() << endl;
        } else {
            cout << "Salonul nu a fost gasit in sistem." << endl;
        }
        cout << "------------------------------------------" << endl;
    }

    void afiseazaToateProgramarile(const ManagerSalon& managerSalon) const {
        if (listaProgramari.empty()) {
            cout << "Nu exista programari inregistrate." << endl;
            return;
        }

        for (const auto& p : listaProgramari) {
            afiseazaProgramare(p, managerSalon);
        }
    }
    bool existaConflict(const Programare& noua) const {
        for (const auto& p : listaProgramari) {
            if (p.getAngajat().getNume() == noua.getAngajat().getNume() &&
                p.getAngajat().getPrenume() == noua.getAngajat().getPrenume() &&
                p.getData() == noua.getData() &&
                p.getOra() == noua.getOra()) {
                return true;
            }
        }
        return false;
    }
    const list<Programare>& getListaProgramari() const {
        return listaProgramari;
    }
    void afiseazaProgramariAngajat(const string& nume, const string& prenume, const ManagerSalon& managerSalon) const {
    bool gasit = false;
    for (const auto& p : listaProgramari) {
        if (p.getAngajat().getNume() == nume && p.getAngajat().getPrenume() == prenume) {
            afiseazaProgramare(p, managerSalon);
            gasit = true;
        }
    }
    if (!gasit) {
        cout << "Angajatul " << nume << " " << prenume << " nu are programari inregistrate." << endl;
    }
}
    void stergeProgramare(const string& numeClient, const string& data, const string& ora) {
        auto it = remove_if(listaProgramari.begin(), listaProgramari.end(),
            [&](const Programare& p) {
                return p.getClient().getNume() == numeClient &&
                       p.getData() == data &&
                       p.getOra() == ora;
            });
        if (it != listaProgramari.end()) {
            listaProgramari.erase(it, listaProgramari.end());
            cout << "Programarea a fost stearsa cu succes." << endl;
        } else {
            cout << "Nu s-a gasit programarea specificata." << endl;
        }
    }
    void afiseazaProgramariClient(const string& nume, const string& prenume, const ManagerSalon& managerSalon) const {
        bool gasit = false;

        for (const auto& p : listaProgramari) {
            if (p.getClient().getNume() == nume && p.getClient().getPrenume() == prenume) {
                afiseazaProgramare(p, managerSalon);
                gasit = true;
            }
        }
        if (!gasit) {
            cout << "Clientul " << nume << " " << prenume << " nu are programari inregistrate." << endl;
        }
    }
};
class ManagerVIP {
private:
    vector<VIP> listaVIP;
public:
    const vector<VIP>& getListaVIP() {
        return listaVIP;
    }
    void adaugaVIP(ManagerClienti& managerClienti, ManagerAngajati& managerAngajati, const ManagerSalon& managerSalon) {
        cout << "--- INTRODUCERE CLIENT VIP ---" << endl;
        string nume, prenume, dataNasterii, numarTelefon;
        cout << "Nume: ";
        getline(cin, nume);
        validareNume(nume);
        cout << "Prenume: ";
        getline(cin, prenume);
        validarePrenume(prenume);
        cout << "Data nasterii (dd.mm.yyyy): ";
        getline(cin, dataNasterii);
        while (!regex_match(dataNasterii, regex("^(0[1-9]|[12][0-9]|3[01])\\.(0[1-9]|1[0-2])\\.(19[0-9]{2}|20[0-9]{2})$"))) {
            cout << "Data invalida. Reintroduceti: ";
            getline(cin, dataNasterii);
        }
        cout << "Numar de telefon (07xxxxxxxx): ";
        getline(cin, numarTelefon);
        while (!regex_match(numarTelefon, regex("^07\\d{8}$"))) {
            cout << "Numar invalid. Reintroduceti: ";
            getline(cin, numarTelefon);
        }
        string preferinte;
        cout << "Preferinte client: ";
        getline(cin, preferinte);
        string functie;
        int aniExperienta;
        cout << "Functie: ";
        getline(cin, functie);
        while (functieCompatibilitati.find(functie) == functieCompatibilitati.end()) {
            cout << "Functia introdusa nu este valida. Reintroduceti: ";
            getline(cin, functie);
        }
        cout << "Ani experienta: ";
        while (!(cin >> aniExperienta) || aniExperienta < 0) {
            cout << "Numar invalid. Reintroduceti: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cin.ignore();
        string codSalon;
        cout << "Codul salonului: ";
        getline(cin, codSalon);
        while (!managerSalon.existaCodSalon(codSalon)) {
            cout << "Cod inexistent. Reintroduceti: ";
            getline(cin, codSalon);
        }
        int numarServicii;
        cout << "Numar servicii: ";
        while (!(cin >> numarServicii) || numarServicii <= 0) {
            cout << "Numar invalid. Reintroduceti: ";
            cin.clear(); cin.ignore(1000, '\n');
        }
        cin.ignore();
        string* listaServicii = new string[numarServicii];
        cout << "Servicii compatibile: ";
        for (const auto& s : functieCompatibilitati[functie]) {
            cout << s << ", ";
        }
        cout << endl;
        for (int i = 0; i < numarServicii; ++i) {
            cout << "Serviciul #" << i + 1 << ": ";
            getline(cin, listaServicii[i]);
            while (find(functieCompatibilitati[functie].begin(), functieCompatibilitati[functie].end(), listaServicii[i]) == functieCompatibilitati[functie].end()) {
                cout << "Serviciu invalid. Reintroduceti: ";
                getline(cin, listaServicii[i]);
            }
        }
        int puncteFidelitate;
        cout << "Puncte fidelitate: ";
        while (!(cin >> puncteFidelitate) || puncteFidelitate < 0) {
            cout << "Numar invalid. Reintroduceti: ";
            cin.clear(); cin.ignore(1000, '\n');
        }
        cin.ignore();
        VIP vip(nume, prenume, dataNasterii, numarTelefon,
                functie, aniExperienta, codSalon, numarServicii, listaServicii,
                preferinte, puncteFidelitate);
        listaVIP.push_back(vip);
        Client client(nume, prenume, dataNasterii, numarTelefon, preferinte);
        Angajat angajat(nume, prenume, dataNasterii, functie, aniExperienta, codSalon, numarServicii, listaServicii, numarTelefon);
        managerClienti.adaugaClient(client);
        managerAngajati.adaugaAngajat(managerSalon, angajat);
        cout << "VIP-ul a fost inregistrat cu succes!" << endl;
        delete[] listaServicii;
    }
    void afiseazaTotiVIPii() const {
        for (const auto& v : listaVIP) {
            v.afiseazaVIP();
        }
    }
    VIP* cautaVIP(const string& nume, const string& prenume) {
        for (auto& vip : listaVIP) {
            if (vip.getNume() == nume && vip.getPrenume() == prenume)
                return &vip;
        }
        return nullptr;
    }
};
void Programare::citesteCuManageri(const ManagerAngajati& managerAngajati, const ManagerClienti& managerClienti) {
    cout << "---------------PROGRAMARE----------------" << endl;
    string numeClient, prenumeClient, numeAngajat, prenumeAngajat;
    cout << "Numele clientului: ";
    getline(cin, numeClient);
    validareNume(numeClient);
    cout << "Prenumele clientului: ";
    getline(cin, prenumeClient);
    validarePrenume(prenumeClient);
    const Client* cl = nullptr;
    for (const auto& c : managerClienti.getListaClienti()) {
        if (c.getNume() == numeClient && c.getPrenume() == prenumeClient) {
            cl = &c;
            break;
        }
    }
    while (!cl) {
        cout << "Clientul nu exista in sistem. Reintroduceti datele.\n";
        cout << "Nume client: "; getline(cin, numeClient); validareNume(numeClient);
        cout << "Prenume client: "; getline(cin, prenumeClient); validarePrenume(prenumeClient);
        for (const auto& c : managerClienti.getListaClienti()) {
            if (c.getNume() == numeClient && c.getPrenume() == prenumeClient) {
                cl = &c;
                break;
            }
        }
    }
    this->client = *cl;
    cout << "Numele angajatului: ";
    getline(cin, numeAngajat);
    validareNume(numeAngajat);
    cout << "Prenumele angajatului: ";
    getline(cin, prenumeAngajat);
    validarePrenume(prenumeAngajat);
    const Angajat* ang = nullptr;
    for (const auto& a : managerAngajati.getListaAngajati()) {
        if (a.getNume() == numeAngajat && a.getPrenume() == prenumeAngajat) {
            ang = &a;
            break;
        }
    }
    while (!ang) {
        cout << "Angajatul nu exista in sistem. Reintroduceti datele.\n";
        cout << "Nume angajat: "; getline(cin, numeAngajat); validareNume(numeAngajat);
        cout << "Prenume angajat: "; getline(cin, prenumeAngajat); validarePrenume(prenumeAngajat);
        for (const auto& a : managerAngajati.getListaAngajati()) {
            if (a.getNume() == numeAngajat && a.getPrenume() == prenumeAngajat) {
                ang = &a;
                break;
            }
        }
    }
    this->angajat = *ang;
    cout << "Serviciile disponibile ale angajatului " << ang->getNume() << " " << ang->getPrenume() << ":\n";
    for (int i = 0; i < ang->getNumarServicii(); ++i) {
        cout << "  - " << ang->getListaServicii()[i] << endl;
    }
    string denumireServiciu;
    bool gasit = false;
    cout << "Alegeti un serviciu din cele afisate anterior.\n";
    cout << "Serviciul ales: ";
    getline(cin, denumireServiciu);
    for (int i = 0; i < ang->getNumarServicii(); ++i) {
        if (denumireServiciu == ang->getListaServicii()[i]) {
            gasit = true;
            break;
        }
    }
    while (!gasit) {
        cout << "Serviciul introdus nu este valid. Reintroduceti: ";
        getline(cin, denumireServiciu);
        for (int i = 0; i < ang->getNumarServicii(); ++i) {
            if (denumireServiciu == ang->getListaServicii()[i]) {
                gasit = true;
                break;
            }
        }
    }
    this->serviciu = Serviciu(denumireServiciu, ang->getFunctie());
    cout << "Data programarii (dd.mm.yyyy): ";
    getline(cin, this->data_programare);
    while (!regex_match(this->data_programare, regex("^(0[1-9]|[12][0-9]|3[01])\\.(0[1-9]|1[0-2])\\.(20[0-9]{2})$")) || !EsteInIntervalDeTreiLuni(this->data_programare)) {
        cout << "Data invalida! Reintroduceti (dd.mm.yyyy, max. 3 luni de acum): ";
        getline(cin, this->data_programare);
    }
    cout << "Ora programarii (hh:mm intre 10:00 si 18:00): ";
    getline(cin, this->ora_programare);
    while (!regex_match(this->ora_programare, regex("^(1[0-7]:[0-5][0-9]|10:00|11:00|12:00|13:00|14:00|15:00|16:00|17:00|18:00)$"))) {
        cout << "Ora invalida! Trebuie sa fie intre 10:00 si 18:00. Reintroduceti: ";
        getline(cin, this->ora_programare);
    }
    cout << "Programarea a fost inregistrata cu succes!" << endl;
    cout << "-----------------------------------------" << endl;
}
class ManagerPersoane {
private:
    vector<Persoana*> persoane;
public:
    void adaugaPersoana(Persoana* p) {
        persoane.push_back(p);
    }
    void afiseazaToatePersoanele() const {
        for (auto p : persoane) {
            p->afiseazaProfil(); // aici fac upcasting
        }
    }
    ~ManagerPersoane() {
        for (auto p : persoane)
            delete p;
    }
};
void ManagerProgramari::adaugaProgramare(ManagerAngajati& managerAngajati,ManagerClienti& managerClienti,ManagerVIP& managerVIP) {
        Programare p;
        p.citesteCuManageri(managerAngajati, managerClienti);
        const string& nume = p.getClient().getNume();
    const string& prenume = p.getClient().getPrenume();
    for (auto& vipRef : managerVIP.getListaVIP()) {
        const Persoana* persoanaPtr = &vipRef; // upcasting de la vip la pers
        const VIP* vipPtr = dynamic_cast<const VIP*>(persoanaPtr);
        if (vipPtr && vipPtr->getNume() == nume && vipPtr->getPrenume() == prenume) {
            VIP& vipModificabil = const_cast<VIP&>(vipRef);
            vipModificabil.adaugaPuncteBonus(1);
            cout << "[BONUS] VIP-ul " << vipPtr->getNume()
                 << " a primit +1 punct. Total: " << vipPtr->getPuncteFidelitate() << endl;
            break;
        }
    }
        while (existaConflict(p)) {
            cout << "Exista deja o alta programare in acest interval orar." << endl;
            cout << "Reintroduceti programarea!"<< endl;
            p.citesteCuManageri(managerAngajati, managerClienti);
        }
        listaProgramari.push_back(p);
    }
// metoda template de scris in fisier toate instantele unei anumite entitati
template <typename T>
void scrieInFisier(const vector<T>& lista, const string& numeFisier) {
    ofstream fout(numeFisier);
    for(const auto& entitate : lista) {
        entitate.afiseaza(fout);
        fout << " ---------------" << endl;
    }
    fout.close();
    cout << "Entitatile au fost exxportate in fisierul: " << numeFisier << endl;
}
// metoda template de citit din fisier date despre saloane si angajati
template <typename T, typename Manager, typename Manager2>
void citesteDinFisier(const string& numeFisier, Manager& manager, Manager2& manager2) {
    ifstream fin(numeFisier);
    while (true) {
        T entitate = T::citesteent(fin);
        manager.adauga(entitate, manager2);
        string separator;
        getline(fin, separator);
        if (fin.eof()) break;
    }
    fin.close();
    cout << "Entitatile au fost citite cu succes din " << numeFisier << endl;
}
Salon Salon :: citesteent(ifstream& fin) {
    string cod, judet, localitate, strada, numar, telefon;
    int nrServicii;
    getline(fin, cod);
    getline(fin, judet);
    getline(fin, localitate);
    getline(fin, strada);
    getline(fin, numar);
    getline(fin, telefon);
    fin >> nrServicii;
    fin.ignore();
    vector<Serviciu> servicii;
    for (int i = 0; i < nrServicii; ++i) {
        string denumire = "", postCompatibil = "nespecificat";
        float pret;
        int durata;
        getline(fin, denumire);
        pret = -1;
        durata = -1;
        Serviciu s(denumire, pret, postCompatibil, durata);
        servicii.push_back(s);
    }
    string linie;
    getline(fin, linie); // separator
    Salon s(cod, judet, localitate, strada, numar, telefon, servicii);
    return s;
}
Angajat Angajat :: citesteent(ifstream& fin) {
    string nume, prenume, dataNasterii, functie, codSalon, telefon;
    int aniExperienta, numarServicii;
    getline(fin, nume);
    getline(fin, prenume);
    getline(fin, dataNasterii);
    getline(fin, functie);
    fin >> aniExperienta;
    fin.ignore();
    getline(fin, codSalon);
    getline(fin, telefon);
    fin >> numarServicii;
    fin.ignore();
    string* listaServicii = new string[numarServicii];
    for (int i = 0; i < numarServicii; ++i) {
        getline(fin, listaServicii[i]);
    }
    string linie;
    getline(fin, linie);
    Angajat a(nume, prenume, dataNasterii, functie, aniExperienta, codSalon, numarServicii, listaServicii, telefon);
    delete[] listaServicii;
    return a;
}

class meniu {
private:
    static meniu* instanta;
    ManagerSalon manager;
    ManagerAngajati manager2;
    ManagerClienti managerClienti;
    ManagerProgramari managerProgramari;
    ManagerVIP managerVIP;
    meniu() {}
public:
    static meniu* getInstance() {
        if (!instanta)
            instanta = new meniu();
        return instanta;
    }
    void ruleazaMeniu() {
        Salon salon1("101", "Bucuresti", "Sector 1", "Calea Victoriei", "10", "0712345678", {
    Serviciu("Tuns bob", 80, "Hair-Stylist", 30),
    Serviciu("Spalat + uscat", 50, "Hair-Stylist", 20)
    });
    Salon salon2("102", "Cluj", "Cluj-Napoca", "Str. Memorandumului", "15", "0723456789", {
        Serviciu("Manichiura cu gel", 100, "Nail Artist", 60),
        Serviciu("Tratament facial", 120, "Cosmetician", 45)
    });
    manager.adaugaSalon(salon1);
    manager.adaugaSalon(salon2);
    string servicii1[] = {"Tuns bob", "Spalat + uscat"};
    Angajat angajat1("Popescu", "Ana", "10.05.1990", "Hair-Stylist", 5, "101", 2, servicii1, "0711223344");
    string servicii2[] = {"Manichiura cu gel"};
    Angajat angajat2("Ionescu", "Maria", "15.07.1985", "Nail Artist", 8, "102", 1, servicii2, "0722334455");
    string servicii3[] = {"Tratament facial", "Pensat sprancene"};
    Angajat angajat3("Georgescu", "Elena", "20.03.1988", "Cosmetician", 10, "102", 2, servicii3, "0733445566");
    manager2.adaugaAngajat(manager, angajat1);
    manager2.adaugaAngajat(manager, angajat2);
    manager2.adaugaAngajat(manager, angajat3);
    Client client1("Pop", "Ioana", "12.08.1995", "0744556677", "Prefera coafuri elegante");
    Client client2("Dumitrescu", "Andrei", "01.01.1990", "0766778899", "Frecventeaza salonul din Cluj");
    managerClienti.adaugaClient(client1);
    managerClienti.adaugaClient(client2);
    Programare prog1(client1, angajat1, Serviciu("Tuns bob", 80, "Hair-Stylist", 30), "14.04.2025", "10:00");
    Programare prog2(client2, angajat2, Serviciu("Manichiura cu gel", 100, "Nail Artist", 60), "15.04.2025", "12:00");
    managerProgramari.adaugaProgramare(prog1);
    managerProgramari.adaugaProgramare(prog2);
        int cod;
        cout << "Bine ati venit! Tastati, in functie de activitatea pe care doriti sa o realizati, cifra corespunzatoare dintre urmatoarele: " << endl;
        cout << "  1  -  introduceti un salon in sistem" << endl;
        cout << "  2  -  introduceti un angajat in sistem" << endl;
        cout << "  3  -  afisati lista tuturor saloanelor din tara" << endl;
        cout << "  4  -  afisati lista saloanelor dintr-un judet" << endl;
        cout << "  5  -  afisati detaliile unui anumit salon, in functie de codul unic" << endl;
        cout << "  6  -  afisati toti angajatii din tara" << endl;
        cout << "  7  -  afisati toti angajatii dintr-un judet" << endl;
        cout << "  8  -  afisati toti angajatii unui salon anume (dupa codul salonului)" << endl;
        cout << "  9  -  afisati detaliile despre un angajat (dupa nume si prenume), inclusiv adresa salonului la care lucreaza" <<endl;
        cout << " 10  -  stergeti un angajat din sistem" << endl;
        cout << " 11  -  stergeti un salon din sistem" << endl;
        cout << " 12  -  adaugati un nou serviciu unui salon deja existent" << endl;
        cout << " 13  -  stergeti un serviciu din lista celor oferite de catre un salon" << endl;
        cout << " 14  -  introduceti un client nou in sistem" << endl;
        cout << " 15  -  stergeti un client din sistem" << endl;
        cout << " 16  -  afiati toti clientii inregistrati" << endl;
        cout << " 17  -  faceti o noua programare" << endl;
        cout << " 18  -  afisati toate programarile existente" << endl;
        cout << " 19  -  afisati toate programarile unui client" << endl;
        cout << " 20  -  afisati toate programarile unui angajat" << endl;
        cout << " 21  -  introduceti un membru VIP in sistem" << endl;
        cout << " 22  -  afisati toti membrii VIP" << endl;
        cout << " 23  -  export date generale" << endl;
        cout << " 24  -  import date" << endl;
        cout << "  0  -  IESIRE" << endl;
        cout << "Codul dumneavoastra : ";
        cin >> cod;
        while (cod != 0) {
            cin.ignore();
            if (cod == 1)
            {
                manager.adaugaSalon();
            }
            else if (cod == 2)
            {
                manager2.adaugaAngajat(manager);
            }
            else if (cod == 3)
            {
                cout << "********* LISTA TUTUROR SALOANELOR DIN TARA *********" << endl;
                manager.afiseazaToateSaloanele();
            }
            else if (cod == 4)
            {
                string judet;
                cout << "Judetul: ";
                getline(cin, judet);
                while (regex_match(judet, regex("^[A-Z][a-zA-Z]*(?:-[A-Z][a-zA-Z]*)*$")) == false)
                {
                    cout << "Judetul pe care l-ati introdus nu este valid! Folositi scrierea corecta (ex: Arad, Cluj-Napoca)!" << endl;
                    cout << "Reintroduceti judetul: ";
                    getline(cin, judet);
                }
                manager.cautaSalonDupaOras(judet);
            }
            else if (cod == 5)
            {
                string cod;
                cout << "Codul unic al salonului (format din 3 cifre): ";
                getline(cin, cod);
                while (!regex_match(cod, regex("\\d{3}$")))
                {
                    cout << "Codul pe care l-ati introdus este invalid! Introduceti, va rugam, un sir de 3 cifre!" << endl;
                    cout << "Reintroduceti codul: ";
                    getline(cin, cod);
                }
                manager.cautaSalonDupaCod(cod);
            }
            else if (cod == 6)
            {
                cout << "********* LISTA TUTUROR ANGAJATILOR DIN TARA *********" << endl;
                manager2.afiseazaTotiAngajatii();
            }
            else if (cod == 7)
            {
                string judet;
                cout << "Judetul: ";
                getline(cin, judet);
                while (regex_match(judet, regex("^[A-Z][a-zA-Z]*(?:-[A-Z][a-zA-Z]*)*$")) == false)
                {
                    cout << "Judetul pe care l-ati introdus nu este valid! Folositi scrierea corecta (ex: Arad, Cluj-Napoca)!" << endl;
                    cout << "Reintroduceti judetul: ";
                    getline(cin, judet);
                }
                manager2.afiseazaAngajatiidinJudet(manager, judet);
            }
            else if (cod == 8)
            {
                string cod;
                cout << "Codul unic al salonului (format din 3 cifre): ";
                getline(cin, cod);
                while (!regex_match(cod, regex("\\d{3}$")))
                {
                    cout << "Codul pe care l-ati introdus este invalid! Introduceti, va rugam, un sir de 3 cifre!" << endl;
                    cout << "Reintroduceti codul: ";
                    getline(cin, cod);
                }
                manager2.afiseazaAngajatiDinSalon(cod);
            }
            else if (cod == 9)
            {
                string nume;
                string prenume;
                cout << "Numele (de familie): ";
                getline(cin, nume);
                while (regex_match(nume, regex("^[A-Z][a-z]*$")) == false)
                {
                    cout << "Numele pe care l-ati introdus nu este valid! Folositi scrierea corecta (ex: Popescu)!" << endl;
                    cout << "Reintroduceti numele: ";
                    getline(cin, nume);
                }
                cout << "Prenumele: ";
                getline(cin, prenume);
                while (regex_match(prenume, regex("^[A-Z][a-zA-Z]*(?: [A-Z][a-zA-Z]*)*$")) == false)
                {
                    cout << "Prenumele pe care l-ati introdus nu este valid! Folositi scrierea corecta (ex: Ion, Ana-Maria)!" << endl;
                    cout << "Reintroduceti prenumele: ";
                    getline(cin, prenume);
                }
                manager2.afiseazaAngajat(manager, nume, prenume);
            }
            else if (cod == 10)
            {
                string nume, prenume;
                cout << "Numele (de familie): ";
                getline(cin, nume);
                while (regex_match(nume, regex("^[A-Z][a-z]*$")) == false)
                {
                    cout << "Numele pe care l-ati introdus nu este valid! Folositi scrierea corecta (ex: Popescu)!" << endl;
                    cout << "Reintroduceti numele: ";
                    getline(cin, nume);
                }
                cout << "Prenumele: ";
                getline(cin, prenume);
                while (regex_match(prenume, regex("^[A-Z][a-zA-Z]*(?: [A-Z][a-zA-Z]*)*$")) == false)
                {
                    cout << "Prenumele pe care l-ati introdus nu este valid! Folositi scrierea corecta (ex: Ion, Ana-Maria)!" << endl;
                    cout << "Reintroduceti prenumele: ";
                    getline(cin, prenume);
                }
                manager2.stergeAngajat(nume, prenume);
            }
            else if (cod == 11)
            {
                string cod;
                cout << "Codul unic al salonului (format din 3 cifre): ";
                getline(cin, cod);
                while (!regex_match(cod, regex("\\d{3}$")))
                {
                    cout << "Codul pe care l-ati introdus este invalid! Introduceti, va rugam, un sir de 3 cifre!" << endl;
                    cout << "Reintroduceti codul: ";
                    getline(cin, cod);
                }
                manager.stergeSalon(cod, manager2);
            }
            else if (cod == 12)
            {
                manager.adaugaserviciuInSalon(manager2);
            }
            else if (cod == 13)
            {
                manager.stergeServiciuDinSalon(manager2);
            }
            else if (cod == 14) {
                managerClienti.adaugaClient();
            }
            else if (cod == 15) {
                string nume, prenume;
                cout << "Numele clientului: "; getline(cin, nume);
                validareNume(nume);
                cout << "Prenumele clientului: "; getline(cin, prenume);
                validarePrenume(prenume);
                managerClienti.stergeClient(nume, prenume);
            }
            else if (cod == 16) {
                managerClienti.afiseazaTotiClientii();
            }
            else if (cod == 17) {
                // Programare p;
                // p.citesteCuManageri(manager2, managerClienti);
                // // verificare conflict
                // while (managerProgramari.existaConflict(p)) {
                //     cout << "Conflict de programare! Reintroduceti:\n";
                //     p.citesteCuManageri(manager2, managerClienti);
                // }
                managerProgramari.adaugaProgramare(manager2, managerClienti, managerVIP);
            }
            else if (cod == 18) {
                managerProgramari.afiseazaToateProgramarile(manager);
            }
            else if (cod == 19){
                string nume, prenume;
                cout << "Numele clientului: ";
                getline(cin, nume);
                while (!regex_match(nume, regex("^[A-Z][a-zA-Z]*(?: [A-Z][a-zA-Z]*)*$"))) {
                    cout << "Numele nu este valid! Trebuie sa inceapa cu majuscula si sa contina doar litere (si eventual spatii)." << endl;
                    cout << "Reintroduceti numele: ";
                    getline(cin, nume);
                }

                cout << "Prenumele clientului: ";
                getline(cin, prenume);
                while (!regex_match(prenume, regex("^[A-Z][a-zA-Z]*(?:[- ][A-Z][a-zA-Z]*)*$"))) {
                    cout << "Prenumele nu este valid! Trebuie sa inceapa cu majuscula si sa contina doar litere (si eventual spatii/cratime)." << endl;
                    cout << "Reintroduceti prenumele: ";
                    getline(cin, prenume);
                }

                if (!Programare::verificaClientExistent(managerClienti, nume, prenume)) {
                    cout << "Clientul nu este inregistrat in sistem!" << endl;
                } else {
                    managerProgramari.afiseazaProgramariClient(nume, prenume, manager);
                }
            }
            else if (cod == 20)
            {
                string nume, prenume;
                cout << "Numele angajatului: ";
                getline(cin, nume);
                while (!regex_match(nume, regex("^[A-Z][a-zA-Z]*(?: [A-Z][a-zA-Z]*)*$"))) {
                    cout << "Numele nu este valid! Trebuie sa inceapa cu majuscula si sa contina doar litere (si eventual spatii)." << endl;
                    cout << "Reintroduceti numele: ";
                    getline(cin, nume);
                }

                cout << "Prenumele angajatului: ";
                getline(cin, prenume);
                while (!regex_match(prenume, regex("^[A-Z][a-zA-Z]*(?:[- ][A-Z][a-zA-Z]*)*$"))) {
                    cout << "Prenumele nu este valid! Trebuie sa inceapa cu majuscula si sa contina doar litere (si eventual spatii/cratime)." << endl;
                    cout << "Reintroduceti prenumele: ";
                    getline(cin, prenume);
                }

                if (!Programare::verificaAngajatExistent(manager2, nume, prenume)) {
                    cout << "Angajatul nu este inregistrat in sistem!" << endl;
                } else {
                    managerProgramari.afiseazaProgramariAngajat(nume, prenume, manager);
                }
            }
            else if (cod == 21) {
                managerVIP.adaugaVIP(managerClienti, manager2, manager);
            }
            else if (cod == 22)
                managerVIP.afiseazaTotiVIPii();
            else if (cod == 23) {
                cout << "Ce date doresti sa exportezi? Angajati (1) sau saloane (2)?" << endl;
                int alegere;
                cout << "Alegerea ta (1/2): " ;
                cin >> alegere;
                string numefis;
                if (alegere == 1) {
                    cout << "Numele fisierului in care vrei sa se salveze datele: ";
                    cin >> numefis;
                    scrieInFisier<Angajat>(manager2.getListaAngajati(), numefis);
                }
                else if (alegere == 2) {
                    cout << "Numele fisierului in care vrei sa se salveze datele: ";
                    cin >> numefis;
                    scrieInFisier<Salon>(manager.getListaSaloane(), numefis);
                }
            }
            else if (cod == 24) {
                cout << "Ce date doresti sa importi? Angajati (1) sau saloane (2)?" << endl;
                int alegere;
                cout << "Alegerea ta (1/2): " ;
                cin >> alegere;
                string numefis;
                if (alegere == 1) {
                    cout << "Numele fisierului din care vrei sa se salveze datele: ";
                    cin >> numefis;
                    citesteDinFisier<Angajat>(numefis, manager2, manager);
                }
                else if (alegere == 2) {
                    cout << "Numele fisierului din care vrei sa se salveze datele: ";
                    cin >> numefis;
                    citesteDinFisier<Salon>(numefis, manager, manager2);
                }
            }
            cout << "Tasteaza urmatorul cod: ";
            cin >> cod;
        }
    }
};
void Angajat::afiseaza(ostream& out) const {
    out << "Angajat: " << nume << " " << prenume << "\n";
    out << "Functie: " << functie << ", Experienta: " << aniExperienta << " ani\n";
    out << "Cod salon: " << codSalonLaCareLucreaza << "\n";
}
void Salon::afiseaza(ostream& out) const {
    out << "Salon: " << codUnicSalon << endl;
    out << "Adresa: " << localitate << judet << strada<< endl;
    out << "Numar contact: " << numarContact << endl;
};
meniu* meniu::instanta = nullptr;
int main()
{
    //testeazaExceptiiServiciu();
    ManagerSalon manager;
    ManagerAngajati manager2;
    ManagerClienti managerClienti;
    ManagerProgramari managerProgramari;
    ManagerVIP managerVIP;
    meniu::getInstance()->ruleazaMeniu();
    return 0;
}
