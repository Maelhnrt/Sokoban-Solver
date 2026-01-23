#include "../include/JeuScene.h"
#include "../include/AffichageGraphique.h"

#include <iomanip>
#include <sstream>
#include <iostream>

namespace sokoban
{
    std::atomic<bool> Solver::arretDemande(false);

    static std::string nomNiveau(int index)
    {
        std::ostringstream oss;
        oss << "./Niveau/" << std::setw(2) << std::setfill('0') << index << ".txt";
        return oss.str();
    }

    JeuScene::JeuScene(int niveau, ChangementScene &m, AffichageGraphique &gfx, bool estBonus)

        : niveau_(niveau),
          progression_("sauvegarde/progression.txt", "sauvegarde/scores.txt"),
          manager_(m),
          gfx_(gfx),
          showPopup_(false),
          animationEnCours_(false),
          indexSolution_(0)
    {
        if (!font_.loadFromFile("asset/police/Minecraft.ttf"))
        {
            std::cerr << "ERREUR : Impossible de charger une police !" << std::endl;
        }

        estBonus_ = estBonus;

        if (!chargerNiveau(niveau_))
        {
            manager_.changerScene(SceneType::Menu, 0);
            return;
        }

        // Config texte Bloqué
        texteBloque_.setFont(font_); //police Minecraft
        texteBloque_.setString("Pas de solution trouvee !");
        texteBloque_.setCharacterSize(40);
        texteBloque_.setFillColor(sf::Color::Red);
        texteBloque_.setOutlineColor(sf::Color::Black);
        texteBloque_.setOutlineThickness(3);
        texteBloque_.setPosition(400, 300);

        fondPopup_.setSize(sf::Vector2f(800, 450));
        fondPopup_.setFillColor(sf::Color(20, 20, 20, 230)); // gris foncé un peu transparent
        fondPopup_.setOutlineColor(sf::Color::White);
        fondPopup_.setOutlineThickness(2);
        fondPopup_.setPosition(290, 100); // changer si nécessaire

        texteResultat_.setFont(font_);
        texteResultat_.setCharacterSize(24);
        texteResultat_.setFillColor(sf::Color::White);
        texteResultat_.setPosition(330, 150);

        // Boutons A*
        rectBoutonAStar_.setSize(sf::Vector2f(200, 50));
        rectBoutonAStar_.setOutlineColor(sf::Color::White);
        rectBoutonAStar_.setOutlineThickness(2);
        rectBoutonAStar_.setPosition(330, 430);

        texteBoutonAStar_.setFont(font_);
        texteBoutonAStar_.setString("Voir A*");
        texteBoutonAStar_.setCharacterSize(24);
        texteBoutonAStar_.setFillColor(sf::Color::White);
        texteBoutonAStar_.setPosition(380, 440);

        // bouton BackTracking
        rectBoutonBackTracking_.setSize(sf::Vector2f(200, 50));
        rectBoutonBackTracking_.setOutlineColor(sf::Color::White);
        rectBoutonBackTracking_.setOutlineThickness(2);
        rectBoutonBackTracking_.setPosition(550, 430);

        texteBoutonBackTracking_.setFont(font_);
        texteBoutonBackTracking_.setString("Voir BT");
        texteBoutonBackTracking_.setCharacterSize(24);
        texteBoutonBackTracking_.setFillColor(sf::Color::White);
        texteBoutonBackTracking_.setPosition(560, 440);

        // bouton Greedy
        rectBoutonGreedy_.setSize(sf::Vector2f(200, 50));
        rectBoutonGreedy_.setOutlineColor(sf::Color::White);
        rectBoutonGreedy_.setOutlineThickness(2);
        rectBoutonGreedy_.setPosition(770, 430);

        texteBoutonGreedy_.setFont(font_);
        texteBoutonGreedy_.setString("Voir Greedy");
        texteBoutonGreedy_.setCharacterSize(24);
        texteBoutonGreedy_.setFillColor(sf::Color::White);
        texteBoutonGreedy_.setPosition(780, 440);

        // affichage instruction interface solver
        texteInstruction_.setFont(font_);
        texteInstruction_.setCharacterSize(18);
        texteInstruction_.setFillColor(sf::Color::Yellow);
        texteInstruction_.setString("Echap : Fermer | G : Arreter les calculs");
        texteInstruction_.setPosition(300, 525);

        // affichage info coup et retour arrière en heut à droite
        std::string txtCoup = "Coup: " + std::to_string(game_->getNbCoups());
        std::string txtRetour = "Retour: " + std::to_string(game_->getNbAnnulations());
        std::string txtNiveau = "Niv " + std::to_string(niveau_);
        std::vector<std::string> tabTxt = {txtCoup, txtRetour, txtNiveau};
        std::vector<Position> pos = {{200, 670}, {25, 670}, {1185, 0}};
        int index = 0;
        for(size_t i = 0; i < 3; i++){
            sf::Text txt;
            txt.setFont(font_);
            txt.setCharacterSize(30);
            txt.setFillColor(sf::Color::White);
            txt.setPosition(pos[index].x, pos[index].y);
            txt.setString(tabTxt[index]);
            index ++;
            txtInfo_.push_back(txt);
        }
    }

    void JeuScene::lancerSolver()
    {
        Solver::arretDemande = false;
        showPopup_ = true;
        calculEnCours_ = true;
        texteResultat_.setString("Calculs en cours... Veuillez patienter.");

        // rapports = "En cours" pour l'affichage
        auto resetRapport = [](Rapport &r, std::string nom)
        {
            r.nomAlgo = nom + " (Calcul...)";
            r.resolu = false;
            r.nbActions = 0;
            r.tempsExecution = 0.0;
        };

        resetRapport(rapportAStar_, "A*");
        resetRapport(rapportBackTracking_, "BackTracking");
        resetRapport(rapportGreedy_, "Greedy");

        // On affiche immédiatement l'état "gris" (en attente)
        rafraichirTexteComparatif();

        // on lance en Arrière-Plan(async)
        // On copie l'état du jeu game_->getEtat()) pour éviter que le joueur ne modifie le jeu pendant le calcul
        Etat etatFige = game_->getEtat();
        Level nivFige = game_->getLevel();

        f_astar_ = std::async(std::launch::async, [nivFige, etatFige]()
                              { 
            SolverAStar s; return s.resoudre(nivFige, etatFige); });

        f_bt_ = std::async(std::launch::async, [nivFige, etatFige]()
                           { 
            SolverBackTracking s; return s.resoudre(nivFige, etatFige); });

        f_greedy_ = std::async(std::launch::async, [nivFige, etatFige]()
                               { 
            SolverGreedy s; return s.resoudre(nivFige, etatFige); });
    }


    void JeuScene::arreterCalculs()
    {
        Solver::arretDemande = true;
        if (calculEnCours_)
        {
            auto forcerArretVisuel = [](Rapport &r, std::string vraiNom) {
                if (r.nomAlgo.find("Calcul...") != std::string::npos)
                {
                    r.nomAlgo = vraiNom; 
                    r.resolu = false;  
                    r.nbActions = 0;
                    r.noeudsExplores = 0; 
                }
            };

            forcerArretVisuel(rapportAStar_, "A*");
            forcerArretVisuel(rapportBackTracking_, "BackTracking");
            forcerArretVisuel(rapportGreedy_, "Greedy");

            rafraichirTexteComparatif();
            
            texteResultat_.setString(texteResultat_.getString() + "\n(Arret force par utilisateur)");

            calculEnCours_ = false;
        }
    }


    void JeuScene::gererEvenement(sf::Event &event)
    {

         //la touche G
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::G)
        {
            if (calculEnCours_) {
                arreterCalculs();
            }
            return; 
        }
        if (showPopup_)
        {
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
            {
                showPopup_ = false;
            }

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2i pixelPos(event.mouseButton.x, event.mouseButton.y);
                sf::Vector2f souris(event.mouseButton.x, event.mouseButton.y);

                std::map<sf::RectangleShape *, Rapport> tabRectRapport;
                tabRectRapport.insert({&rectBoutonAStar_, rapportAStar_});
                tabRectRapport.insert({&rectBoutonBackTracking_, rapportBackTracking_});
                tabRectRapport.insert({&rectBoutonGreedy_, rapportGreedy_});

                for (auto &[rect, rapport] : tabRectRapport)
                {
                    cliqueBoutonAlgo(rapport, *rect, souris);
                }
            }
            return;
        }
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::H)
        {
            lancerSolver();
            return;
        }

        if (!game_)
            return;
        Input::Resultat res = input_.lire(event);

        switch (res.action)
        {
        case Input::Action::Deplacement:
            game_->deplacerJoueur(res.direction);
            break;
        case Input::Action::Annuler:
            game_->annuler();
            break;
        case Input::Action::Quitter:
            Solver::arretDemande = true;
            manager_.changerScene(SceneType::Menu);
            break;
        default:
            break;
        }
    }

    void JeuScene::mettreAJour()
    {
        if (!game_)
            return;

        //gestion asynchrone
        if (showPopup_ && calculEnCours_)
        {
            bool unChangement = false;
            auto timeout = std::chrono::seconds(0); 

            // Vérifie si A* a fini
            if (f_astar_.valid() && f_astar_.wait_for(timeout) == std::future_status::ready)
            {
                rapportAStar_ = f_astar_.get();
                unChangement = true;
            }
            // Vérifie si BackTracking a fini
            if (f_bt_.valid() && f_bt_.wait_for(timeout) == std::future_status::ready)
            {
                rapportBackTracking_ = f_bt_.get();
                unChangement = true;
            }
            // Vérifie si Greedy a fini
            if (f_greedy_.valid() && f_greedy_.wait_for(timeout) == std::future_status::ready)
            {
                rapportGreedy_ = f_greedy_.get();
                unChangement = true;
            }

            if (unChangement)
            {
                rafraichirTexteComparatif();
            }
        }

        if (animationEnCours_)
        {
            if (timerAnimation_.getElapsedTime().asSeconds() > 0.15f)
            {
                if (indexSolution_ < (int)solution_.size())
                {
                    game_->deplacerJoueur(solution_[indexSolution_]);
                    indexSolution_++;
                    timerAnimation_.restart();
                }
                else
                {
                    animationEnCours_ = false;
                }
            }
            return;
        }

        if (game_->estGagne())
        {
            progression_.sauvegarderProgression(niveau_, estBonus_);
            int coups = game_->getNbCoups();
            float temps = chronometre_.getElapsedTime().asSeconds();
            progression_.sauvegarderSiMeilleur(niveau_, coups, temps, estBonus_);

            int suivant = niveau_ + 1;
            if (!chargerNiveau(suivant))
            {
                manager_.changerScene(SceneType::Menu, 0);
            }
        }
    }

    void JeuScene::dessiner(sf::RenderWindow &window)
    {
        if (!game_)
            return;
        gfx_.afficherPlateau(game_->getEtat(), game_->getLevel());

        if (showPopup_)
        {
            window.draw(fondPopup_);
            window.draw(texteResultat_);
            window.draw(texteInstruction_);

            window.draw(rectBoutonAStar_);
            window.draw(texteBoutonAStar_);


            window.draw(rectBoutonBackTracking_);
            window.draw(texteBoutonBackTracking_);

            window.draw(rectBoutonGreedy_);
            window.draw(texteBoutonGreedy_);
        }

        mettreAJourInfoTexte();
        for(auto &i : txtInfo_){
            window.draw(i);
        }
    }

    
    bool JeuScene::chargerNiveau(int niveau)
    {
        Level lvl;
        Etat etat;
        etat.positionCaisse.clear();

        try
        {
            if(!estBonus_){
                ChargeurNiveau::charger(nomNiveau(niveau), lvl, etat);
            }else{
                std::string chemin = "./Niveau/B_" + std::to_string(niveau) + ".txt";
                std::cout << "CHARGEMENT DU FICHIER : " << chemin << "\n";
                ChargeurNiveau::charger(chemin, lvl, etat);
            }
        }
        catch (...)
        {
            return false;
        }

        level_ = lvl;
        etat_ = etat;
        niveau_ = niveau;

        game_ = std::make_unique<Game>(level_, etat_);
        gfx_.InitialiserAffichage(game_->getLevel());

        chronometre_.restart();

        return true;
    }

    /**
     * Ajoute l'evenement cliquer sur les boutons des solveurs
     *
     * @param Rapport r rapport du solveur
     * @param rect rectangle du bouton du solveur
     * @param souris curseur de la souris
     */
    void JeuScene::cliqueBoutonAlgo(Rapport r, sf::RectangleShape &rect, sf::Vector2f souris)
    {
        if (rect.getGlobalBounds().contains(souris))
        {
            if (r.resolu && rect.getGlobalBounds().contains(souris))
            {
                if (calculEnCours_) arreterCalculs();
                solution_ = r.chemin;
                showPopup_ = false;
                animationEnCours_ = true;
                indexSolution_ = 0;
                timerAnimation_.restart();
            }
        }
    }

    void JeuScene::mettreAJourInfoTexte()
    {
        std::string txtCoup = "Coup: " + std::to_string(game_->getNbCoups());
        std::string txtRetour = "Retour: " + std::to_string(game_->getNbAnnulations());
        std::string txtNiveau = "Niv " + std::to_string(niveau_);
        std::vector<std::string> tabString = {txtCoup, txtRetour, txtNiveau};
        int index = 0;
        for(auto &i : txtInfo_){
            i.setString(tabString[index]);
            index++;
        }
    }
    void JeuScene::rafraichirTexteComparatif()
    {
        std::string msg = "COMPARATIF DES ALGORITHMES :\n\n";

        std::map<sf::RectangleShape *, Rapport> tabRectRapport;
        tabRectRapport.insert({&rectBoutonAStar_, rapportAStar_});
        tabRectRapport.insert({&rectBoutonBackTracking_, rapportBackTracking_});
        tabRectRapport.insert({&rectBoutonGreedy_, rapportGreedy_});

        for (auto &[rect, rapport] : tabRectRapport)
        {
            ecrireMessageSolver(rapport, *rect, msg);
        }
        texteResultat_.setString(msg);
    }

    void JeuScene::ecrireMessageSolver(Rapport r, sf::RectangleShape &rect, std::string &msg)
    {
        msg += "[ " + r.nomAlgo + " ]";

        // Détection si c'est encore en calcul (basé sur le nom donné dans lancerSolver)
        if (r.nomAlgo.find("Calcul...") != std::string::npos)
        {
            msg += " ... En cours ...\n";
            rect.setFillColor(sf::Color(100, 100, 100)); // Gris
        }
        else if (r.resolu)
        {
            msg += " Succes : " + std::to_string(r.nbActions) + " coups | " + std::to_string(r.noeudsExplores) + " noeuds (" + std::to_string(r.tempsExecution).substr(0, 5) + "s)\n";
            rect.setFillColor(sf::Color(0, 150, 0)); // Vert
        }
        else
        {
            msg += " Echec / Trop long\n";
            rect.setFillColor(sf::Color(150, 0, 0)); // Rouge
        }
        msg += "\n";
    }
}