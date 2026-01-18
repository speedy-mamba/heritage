#include <iostream>
#include <string>
using namespace std;

class Vehicule{
   protected:
        std::string id_ ;
        double vmax_ ;
   public:
    Vehicule(std::string id , double vmax)
    :id_(id) ,vmax_(vmax)
    {
        std::cout << "Construct Vehicule\n";
    }
    
    virtual ~Vehicule() {
        std::cout << "Destruct Vehicule\n";
    }
    
   void demarrer() const {
    std::cout<<"Vehicule " << id_<< " demarre\n" ;
    }
    
   virtual  void afficher()const {
    std::cout<<"Vehicule " << id_ << " vitesse max " << vmax_ ;
    }
};

class Batterie {
public:
    Batterie() { 
        std::cout << "Construct Batterie\n"; 
    }
    ~Batterie() { 
        std::cout << "Destruct Batterie\n"; 
    }
};

class VeloElectrique : public Vehicule{
private:
     double batterie_;
     Batterie bat_;
     const int serie_;
     Batterie& batRef_;
public :
    VeloElectrique(std::string id , double vmax , double batterie, int serie, Batterie& ref)
    : Vehicule(id , vmax),
    bat_(),
    serie_(serie),
    batRef_(ref),
    batterie_(batterie)
    {
        std::cout << "Construct VeloElectrique\n";
    }
    
    ~VeloElectrique() {
        std::cout << "Destruct VeloElectrique\n";
    }
    
    void afficher() const override {
    Vehicule::afficher();
    std::cout<< " batterie " << batterie_ << "%\n";
    }
};

class VeloPublic : public Vehicule {
public:
    VeloPublic(std::string id, double vmax) : Vehicule(std::move(id), vmax) {}
};

class VeloProtected : protected Vehicule {
public:
    VeloProtected(std::string id, double vmax) : Vehicule(std::move(id), vmax) {}
};

class VeloPrivate : private Vehicule {
public:
    VeloPrivate(std::string id, double vmax) : Vehicule(std::move(id), vmax) {}
};

class Scooter : public Vehicule {
public:
    Scooter(std::string id, double vmax)
        : Vehicule(id, vmax)
    {
    }
    void afficher(int precision) const {
        std::cout << "Scooter ID: " << id_ << ", Vmax: " << vmax_ << " (precision: " << precision << ")\n";
    }
};

int main () {
    Batterie batExterne;
    VeloElectrique v("VE-01", 45, 80, 2024, batExterne);
    v.demarrer();
    v.afficher();
    
    // Question 1: Un VeloElectrique est un Vehicule donc ca fait du sens d'utiliser l'heritage.
    // On peut utiliser un VeloElectrique partout ou on attend un Vehicule.
    
    std::cout << "\nTest VeloPublic\n";
    VeloPublic vp("VP-01", 30);
    vp.demarrer();
    
    std::cout << "\nTest VeloProtected\n";
    VeloProtected vpr("VPR-01", 35);
    // vpr.demarrer();
    
    std::cout << "\nTest VeloPrivate\n";
    VeloPrivate vpi("VPI-01", 40);
    // vpi.demarrer();
    
    // Question 2: En héritage public, les membres public de la base deviennent public dans la dérivée
    // En héritage protected, ils deviennent protected.
    // En héritage private, ils deviennent private.
    
    std::cout << "\nTest Scooter\n";
    Scooter s("SC-01", 60);
    // s.afficher();
    s.afficher(2);
    s.Vehicule::afficher();
    std::cout << "\n";
    
    // Question 3: Avec override le compilateur verifie qu'on redefinit bien une methode qui existe.
    // Si on fait une erreur comme afficher(int) au lieu de afficher() ca donne une erreur.
    // Sans override ca compile mais c'est pas un vrai override ca masque juste l'ancienne methode.
    
    // Question 4: Ordre de construction: 1.Classe parente 2.Membres dans l'ordre de declaration 3.Corps du constructeur
    // Destruction c'est l'inverse. L'ordre dans la liste d'initialisation change rien.
    
    return 0;
}