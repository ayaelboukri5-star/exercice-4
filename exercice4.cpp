#include <iostream>
#include <memory>
#include <string>
#include <vector>

// ---------- Classe mere ----------
class Vehicule {
private:
    std::string marque, modele;
    int annee, vitesseMax;
    static int nbVehicules; // partage par tous les objets

public:
    Vehicule(const std::string& marque, const std::string& modele, int annee, int vitesseMax)
        : marque(marque), modele(modele), annee(annee), vitesseMax(vitesseMax) {
        ++nbVehicules;
    }
    Vehicule(const Vehicule&) = delete; // pas de copie non comptee
    virtual ~Vehicule() { std::cout << "Destruction du vehicule " << marque << '\n'; }

    std::string getMarque() const { return marque; }
    std::string getModele() const { return modele; }
    int getAnnee() const { return annee; }
    int getVitesseMax() const { return vitesseMax; }
    void setMarque(const std::string& m) { marque = m; }
    void setModele(const std::string& m) { modele = m; }
    void setAnnee(int a) { annee = a; }
    void setVitesseMax(int v) { vitesseMax = v; }

    virtual void afficherInfos() const {
        std::cout << marque << ' ' << modele << " | Annee: " << annee
                  << " | Vitesse max: " << vitesseMax << " km/h\n";
    }

    static int getNbVehicules() { return nbVehicules; }
};

int Vehicule::nbVehicules = 0;

// ---------- Voiture ----------
class Voiture : public Vehicule {
private:
    int nombrePortes;
    std::string carburant;

public:
    Voiture(const std::string& marque, const std::string& modele, int annee, int vitesseMax,
            int nombrePortes, const std::string& carburant)
        : Vehicule(marque, modele, annee, vitesseMax),
          nombrePortes(nombrePortes), carburant(carburant) {}
    ~Voiture() override { std::cout << "Destruction de la voiture\n"; }

    int getNombrePortes() const { return nombrePortes; }
    std::string getCarburant() const { return carburant; }
    void setNombrePortes(int n) { nombrePortes = n; }
    void setCarburant(const std::string& c) { carburant = c; }

    void afficherInfos() const override {
        std::cout << "[Voiture] ";
        Vehicule::afficherInfos();
        std::cout << "  Portes: " << nombrePortes << " | Carburant: " << carburant << '\n';
    }
};

// ---------- Camion ----------
class Camion : public Vehicule {
private:
    double chargeMax; // en tonnes

public:
    Camion(const std::string& marque, const std::string& modele, int annee, int vitesseMax,
           double chargeMax)
        : Vehicule(marque, modele, annee, vitesseMax), chargeMax(chargeMax) {}
    ~Camion() override { std::cout << "Destruction du camion\n"; }

    double getChargeMax() const { return chargeMax; }
    void setChargeMax(double c) { chargeMax = c; }

    void afficherInfos() const override {
        std::cout << "[Camion] ";
        Vehicule::afficherInfos();
        std::cout << "  Charge max: " << chargeMax << " tonnes\n";
    }
};

// ---------- Moto ----------
class Moto : public Vehicule {
private:
    int cylindree; // en cm3

public:
    Moto(const std::string& marque, const std::string& modele, int annee, int vitesseMax,
         int cylindree)
        : Vehicule(marque, modele, annee, vitesseMax), cylindree(cylindree) {}
    ~Moto() override { std::cout << "Destruction de la moto\n"; }

    int getCylindree() const { return cylindree; }
    void setCylindree(int c) { cylindree = c; }

    void afficherInfos() const override {
        std::cout << "[Moto] ";
        Vehicule::afficherInfos();
        std::cout << "  Cylindree: " << cylindree << " cm3\n";
    }
};

// ---------- Programme principal ----------
int main() {
    std::vector<std::unique_ptr<Vehicule>> vehicules;
    vehicules.push_back(std::make_unique<Voiture>("Dacia", "Logan", 2023, 180, 4, "Diesel"));
    vehicules.push_back(std::make_unique<Camion>("Volvo", "FH16", 2021, 120, 20.0));
    vehicules.push_back(std::make_unique<Moto>("Yamaha", "MT-07", 2024, 210, 689));

    // Polymorphisme : la bonne methode est choisie a l'execution
    for (const auto& v : vehicules) v->afficherInfos();

    std::cout << "\nNombre total de vehicules crees : " << Vehicule::getNbVehicules() << "\n\n";
    return 0;
}