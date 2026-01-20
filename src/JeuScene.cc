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

    JeuScene::JeuScene(int niveau, ChangementScene &m, AffichageGraphique &gfx, sf::RenderWindow &window, bool estBonus)

        : niveau_(niveau),
          fenetreJeu(window),
          progression_("sauvegarde/progression.txt", "sauvegarde/scores.txt"),
          manager_(m),
          gfx_(gfx),
          showPopup_(false),
          animationEnCours_(false),
          indexSolution_(0)
    {
        estBonus_ = estBonus;
        if (!chargerNiveau(niveau_))
        {
            manager_.changerScene(SceneType::Menu, 0);
            return;
        }

        if (!font_.loadFromFile("asset/police/Minecraft.ttf"))
        {
            std::cerr << "ERREUR : Impossible de charger une police !" << std::endl;
        }

        // Config texte Bloqué
        texteBloque_.setFont(font_); //police Minecraft
        texteBloque_.setString("Pas de solution trouvee !");
        texteBloque_.setCharacterSize(40);
        texteBloque_.setFillColor(sf::Color::Red);
        texteBloque_.setOutlineColor(sf::Color::Black);
        texteBloque_.setOutlineThickness(3);
        texteBloque_.setPosition(400, 300);

        fondPopup_.setSize(sf::Vector2f(800, 600));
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
        rectBoutonAStar_.setPosition(330, 470);

        texteBoutonAStar_.setFont(font_);
        texteBoutonAStar_.setString("Voir A*");
        texteBoutonAStar_.setCharacterSize(24);
        texteBoutonAStar_.setFillColor(sf::Color::White);
        texteBoutonAStar_.setPosition(380, 480);

        // bouton BackTracking
        rectBoutonBackTracking_.setSize(sf::Vector2f(200, 50));
        rectBoutonBackTracking_.setOutlineColor(sf::Color::White);
        rectBoutonBackTracking_.setOutlineThickness(2);
        rectBoutonBackTracking_.setPosition(550, 470);

        texteBoutonBackTracking_.setFont(font_);
        texteBoutonBackTracking_.setString("Voir BT");
        texteBoutonBackTracking_.setCharacterSize(24);
        texteBoutonBackTracking_.setFillColor(sf::Color::White);
        texteBoutonBackTracking_.setPosition(560, 480);

        // boutons BFS
        rectBoutonBFS_.setSize(sf::Vector2f(200, 50));
        rectBoutonBFS_.setOutlineColor(sf::Color::White);
        rectBoutonBFS_.setOutlineThickness(2);
        rectBoutonBFS_.setPosition(770, 470); // En bas à droite

        texteBoutonBFS_.setFont(font_);
        texteBoutonBFS_.setString("Voir BFS");
        texteBoutonBFS_.setCharacterSize(24);
        texteBoutonBFS_.setFillColor(sf::Color::White);
        texteBoutonBFS_.setPosition(780, 480);

        // bouton IDAStar
        rectBoutonIDAStar_.setSize(sf::Vector2f(200, 50));
        rectBoutonIDAStar_.setOutlineColor(sf::Color::White);
        rectBoutonIDAStar_.setOutlineThickness(2);
        rectBoutonIDAStar_.setPosition(330, 540);

        texteBoutonIDAStar_.setFont(font_);
        texteBoutonIDAStar_.setString("Voir IDA*");
        texteBoutonIDAStar_.setCharacterSize(24);
        texteBoutonIDAStar_.setFillColor(sf::Color::White);
        texteBoutonIDAStar_.setPosition(380, 550);

        // bouton Greedy
        rectBoutonGreedy_.setSize(sf::Vector2f(200, 50));
        rectBoutonGreedy_.setOutlineColor(sf::Color::White);
        rectBoutonGreedy_.setOutlineThickness(2);
        rectBoutonGreedy_.setPosition(550, 540);

        texteBoutonGreedy_.setFont(font_);
        texteBoutonGreedy_.setString("Voir Greedy");
        texteBoutonGreedy_.setCharacterSize(24);
        texteBoutonGreedy_.setFillColor(sf::Color::White);
        texteBoutonGreedy_.setPosition(560, 550);

        // affichage instruction interface solver
        texteInstruction_.setFont(font_);
        texteInstruction_.setCharacterSize(18);
        texteInstruction_.setFillColor(sf::Color::Yellow);
        texteInstruction_.setString("Echap : Fermer");
        texteInstruction_.setPosition(360, 600);

        // affichage bouton indice en bas à gacuhe
        rectBoutonIndice_.setSize(sf::Vector2f(200, 50));
        rectBoutonIndice_.setFillColor(sf::Color(230, 220, 100));
        rectBoutonIndice_.setOutlineColor(sf::Color::White);
        rectBoutonIndice_.setOutlineThickness(2);
        rectBoutonIndice_.setPosition(10, 660);

        texteBoutonIndice_.setFont(font_);
        texteBoutonIndice_.setString("Indice");
        texteBoutonIndice_.setCharacterSize(24);
        texteBoutonIndice_.setFillColor(sf::Color(30, 30, 30));
        texteBoutonIndice_.setPosition(60, 670);

        // affichage info coup et retour arrière en heut à droite
        std::string txtCoup = "Coup: " + std::to_string(game_->getNbCoups());
        std::string txtRetour = "Retour: " + std::to_string(game_->getNbAnnulations());
        texteCoup_.setFont(font_);
        texteCoup_.setString(txtCoup);
        // texteCoup_.setCharacterSize(24);
        texteCoup_.setFillColor(sf::Color::White);
        texteCoup_.setPosition(400, 670);

        texteRetour_.setFont(font_);
        texteRetour_.setString(txtRetour);
        // texteRetour_.setCharacterSize(24);
        texteRetour_.setFillColor(sf::Color::White);
        texteRetour_.setPosition(225, 670);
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

        resetRapport(rapportBFS_, "BFS");
        resetRapport(rapportAStar_, "A*");
        resetRapport(rapportBackTracking_, "BackTracking");
        resetRapport(rapportIDAStar_, "IDA*");
        resetRapport(rapportGreedy_, "Greedy");

        // On affiche immédiatement l'état "gris" (en attente)
        rafraichirTexteComparatif();

        // on lance en Arrière-Plan(async)
        // On copie l'état du jeu game_->getEtat()) pour éviter que le joueur ne modifie le jeu pendant le calcul
        Etat etatFige = game_->getEtat();
        Level nivFige = game_->getLevel();

        f_bfs_ = std::async(std::launch::async, [nivFige, etatFige]()
                            { 
            SolverBFS s; return s.resoudre(nivFige, etatFige); });

        f_astar_ = std::async(std::launch::async, [nivFige, etatFige]()
                              { 
            SolverAStar s; return s.resoudre(nivFige, etatFige); });

        f_bt_ = std::async(std::launch::async, [nivFige, etatFige]()
                           { 
            SolverBackTracking s; return s.resoudre(nivFige, etatFige); });

        f_ida_ = std::async(std::launch::async, [nivFige, etatFige]()
                            { 
            SolverIDAStar s; return s.resoudre(nivFige, etatFige); });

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

            forcerArretVisuel(rapportBFS_, "BFS");
            forcerArretVisuel(rapportAStar_, "A*");
            forcerArretVisuel(rapportBackTracking_, "BackTracking");
            forcerArretVisuel(rapportIDAStar_, "IDA*");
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
                tabRectRapport.insert({&rectBoutonBFS_, rapportBFS_});
                tabRectRapport.insert({&rectBoutonIDAStar_, rapportIDAStar_});
                tabRectRapport.insert({&rectBoutonGreedy_, rapportGreedy_});

                for (auto &[rect, rapport] : tabRectRapport)
                {
                    cliqueBoutonAlgo(rapport, *rect, souris);
                }
            }
            return;
        }
        /**
         * Si le bouton indice est survolé
         */
        if (event.type == sf::Event::MouseMoved)
        {
            sf::Vector2f mousePos(event.mouseMove.x, event.mouseMove.y);
            if (rectBoutonIndice_.getGlobalBounds().contains(mousePos))
            {
                rectBoutonIndice_.setFillColor(sf::Color(250, 240, 130));
                texteBoutonIndice_.setFillColor(sf::Color::Black);
            }
            else
            {
                rectBoutonIndice_.setFillColor(sf::Color(230, 220, 100));
                texteBoutonIndice_.setFillColor(sf::Color(30, 30, 30));
            }
        }
        /**
         * Si le bouton indice est cliqué
         */
        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
        {
            sf::Vector2f mousePos((float)event.mouseButton.x, (float)event.mouseButton.y);
            if (rectBoutonIndice_.getGlobalBounds().contains(mousePos))
            {
                gererBoutonIndice();
            }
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
            mettreAJourCoup();
            break;
        case Input::Action::Annuler:
            game_->annuler();
            mettreAJourRetourArriere();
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

            // Vérifie si BFS a fini
            if (f_bfs_.valid() && f_bfs_.wait_for(timeout) == std::future_status::ready)
            {
                rapportBFS_ = f_bfs_.get();
                unChangement = true;
            }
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
            // Vérifie si IDA* a fini
            if (f_ida_.valid() && f_ida_.wait_for(timeout) == std::future_status::ready)
            {
                rapportIDAStar_ = f_ida_.get();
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
                    mettreAJourCoup();
                    mettreAJourRetourArriere();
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
            progression_.sauvegarderProgression(niveau_);
            int coups = game_->getNbCoups();
            float temps = chronometre_.getElapsedTime().asSeconds();
            progression_.sauvegarderSiMeilleur(niveau_, coups, temps);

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

            window.draw(rectBoutonBFS_);
            window.draw(texteBoutonBFS_);

            window.draw(rectBoutonBackTracking_);
            window.draw(texteBoutonBackTracking_);

            window.draw(rectBoutonIDAStar_);
            window.draw(texteBoutonIDAStar_);

            window.draw(rectBoutonGreedy_);
            window.draw(texteBoutonGreedy_);
        }
        window.draw(rectBoutonIndice_);
        window.draw(texteBoutonIndice_);

        window.draw(texteCoup_);
        window.draw(texteRetour_);

        // affichage du niveau en haut à gauche
        std::string textNiveau = "Niv " + std::to_string(niveau_);
        sf::Text nb_niv;
        nb_niv.setPosition(1190, 0);
        nb_niv.setFont(font_);
        nb_niv.setFillColor(sf::Color::White);
        nb_niv.setString(textNiveau);
        window.draw(nb_niv);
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

        mettreAJourCoup();
        mettreAJourRetourArriere();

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

    void JeuScene::mettreAJourCoup()
    {
        std::string txt = "Coup: " + std::to_string(game_->getNbCoups());
        texteCoup_.setString(txt);
        fenetreJeu.draw(texteCoup_);
    }
    void JeuScene::mettreAJourRetourArriere()
    {
        std::string txt = "Retour: " + std::to_string(game_->getNbAnnulations());
        texteRetour_.setString(txt);
        fenetreJeu.draw(texteRetour_);
    }

    void JeuScene::gererBoutonIndice()
    {
        SolverAStar solver;
        Etat etatInit = game_->getEtat();

        // lancement d'un solveur
        Rapport r = solver.resoudre(game_->getLevel(), etatInit);

        if (r.resolu)
        {
            Etat curr = etatInit;
            MoveResult mv;
            bool caisseTrouvee = false;
            Position posCaisseGhost;
            std::vector<Direction> c;
            int i = 0;
            // On simule les mouvement jusqu'à ce qu'une caisse soit poussée
            for (auto dir : r.chemin)
            {
                mv = Solver::simulerMouvement(game_->getLevel(), curr, dir);
                c.push_back(r.chemin[i]);
                if (mv.aPousse)
                {
                    for (Position p : mv.nouvelEtat.positionCaisse)
                    {
                        if (curr.positionCaisse.count(p) == 0)
                        {
                            posCaisseGhost = p;
                            caisseTrouvee = true;
                            break;
                        }
                    }
                    break;
                }
                curr = mv.nouvelEtat;
                i++;
            }

            if (caisseTrouvee)
            {
                solution_ = c;
                showPopup_ = false;
                animationEnCours_ = true;
                indexSolution_ = 0;
                timerAnimation_.restart();
            }
        }
    }

    void JeuScene::rafraichirTexteComparatif()
    {
        std::string msg = "COMPARATIF DES ALGORITHMES :\n\n";

        std::map<sf::RectangleShape *, Rapport> tabRectRapport;
        tabRectRapport.insert({&rectBoutonAStar_, rapportAStar_});
        tabRectRapport.insert({&rectBoutonBackTracking_, rapportBackTracking_});
        tabRectRapport.insert({&rectBoutonBFS_, rapportBFS_});
        tabRectRapport.insert({&rectBoutonIDAStar_, rapportIDAStar_});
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