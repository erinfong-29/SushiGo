/*
 * game.cpp
 * Author: Erin Fong
 * Date: 12/2/2026
 * Purpose: Implements a game of Sushi Go!
 */

#include "game.h"

//constructor
Game::Game(string filename, string play_chopsticks){
    //include chopsticks or not
    if(play_chopsticks == "true"){
        this->play_chopsticks = true;
    }else{
        this->play_chopsticks = false;
    }  

    // Read from the input file to initialise the deck
    // Open the given file
    ifstream infile(filename);
    if (infile.fail()) {
        cerr << "ERROR: Error opening file: "
             << filename << endl;
        exit(EXIT_FAILURE);
    }

    //read header line
    string headerType;
    string headerCount;
    infile >> headerType;
    infile >> headerCount;

    string sushiType;
    int makiCount;
    while (infile >> sushiType) {
        if (sushiType == "Maki") {
            infile >> makiCount; //get maki count
        } else {
            makiCount = 0;
        }
        if (sushiType == "Chopsticks" && !this->play_chopsticks) {
            makiCount = 0;
            continue;
        }
        //create new card object and give it
        //a sushi type and maki count
        Card *newCard = new Card;
        newCard->setSushiType(sushiType);
        newCard->setMakiCount(makiCount);
        deck.push_back(newCard);
    }
    infile.close();
}

//main game loop
void Game::playGame(){
    int card_index;
    string play_on;

    //initialize number of pudding cards for future use
    int playerA_pudding = 0;
    int playerB_pudding = 0;
    int playerC_pudding = 0;
    //play three rounds
    for(int round = 0; round < ROUNDS; round++){
        //Deal 9 cards to each player
        //create card and vector objects to store the hands
        Card *playerOneCard;
        Card *playerTwoCard;
        Card *playerThreeCard;
        Vector playerOneHand;
        Vector playerTwoHand;
        Vector playerThreeHand;
        for (int i = 0; i < 9; i++) {
            //give player one the last card in the deck
            playerOneCard = deck.at(deck.size() - 1);
            playerOneHand.push_back(playerOneCard);
            //get rid of the last card
            deck.pop_back();

            //give player new last card
            playerTwoCard = deck.at(deck.size() - 1);
            playerTwoHand.push_back(playerTwoCard);
            //get rid of the last card
            deck.pop_back();

            //give player three the new last card
            playerThreeCard = deck.at(deck.size() - 1);
            playerThreeHand.push_back(playerThreeCard);
            
            //get rid of the last card
            deck.pop_back();
        }

        //give the players their hands
        players[0].setPassingHand(&playerOneHand);
        players[1].setPassingHand(&playerTwoHand);
        players[2].setPassingHand(&playerThreeHand);

        //select and pass all 27 cards
        for(int card = 0; card < CARD_HAND; card++){
            Card *selectCardOne;
            Card *selectCardTwo;
            Card *selectCardThree;
            Card *selectCard;
            Vector *playerCards;
            for(int player = 0; player < PLAYER_COUNT; player++){
                board.drawBoard(players, player);

                cout << " Player " << player + 1 << ", select a card: ";
                cin >> card_index;
                if(!cin){ //bail out of game if they enter a non-number
                    cerr << " INVALID INPUT: No game for you!\n";
                    exit(EXIT_FAILURE);
                }

                //Set aside selected card
                playerCards = players[player].getPassingHand();
                int valid_index = playerCards->size();

                //if card_index
                while (card_index > valid_index || card_index < 1) {
                    cout << "    Please enter a valid number between 1 and " 
                    << valid_index << ": ";
                    cin >> card_index;
                }
                selectCard = playerCards->at(card_index - 1);
                if (player == 0) {
                    //sets player 1's card as the selected card
                    selectCardOne = selectCard;
                    playerCards->erase(card_index - 1);
                } else if (player == 1) {
                    //sets player 1's card as the selected card
                    selectCardTwo = selectCard;
                    playerCards->erase(card_index - 1);
                } else if (player == 2) {
                    //sets player 1's card as the selected card
                    selectCardThree = selectCard;
                    playerCards->erase(card_index - 1);
                }
            }
            //Reveal selected cards
            players[0].setRevealedCards(selectCardOne);
            players[1].setRevealedCards(selectCardTwo);
            players[2].setRevealedCards(selectCardThree);

            //Pass deck to the right
            //create temporary decks of the current hands
            Vector *tempDeckOne;
            Vector *tempDeckTwo;
            Vector *tempDeckThree;
            //store the players' next hand in their temporary decks
            tempDeckOne = players[2].getPassingHand();
            tempDeckTwo = players[0].getPassingHand();
            tempDeckThree = players[1].getPassingHand();
            //give the players their new hands
            players[0].setPassingHand(tempDeckOne);
            players[1].setPassingHand(tempDeckTwo);
            players[2].setPassingHand(tempDeckThree);
        }

        //update scores
        int a;
        int b;
        int c;
        //loop through combinations of players
        for (int i = 0; i < 3; i++) {
            if (i == 0) {
                a = 0;
                b = 1;
                c = 2;
            } else if (i == 1) {
                a = 1;
                b = 2;
                c = 0;
            } else if (i == 2) {
                a = 2;
                b = 0;
                c = 1;
            }

            //get their cards
            Vector *playerA = players[a].getRevealedCards();
            Vector *playerB = players[b].getRevealedCards();
            Vector *playerC = players[c].getRevealedCards();
            Card *playerA_card;
            Card *playerB_card;
            Card *playerC_card;
            string cardType;
            //numbers of each card for scoring
            int playerA_countM = 0;
            int playerB_countM = 0;
            int playerC_countM = 0;
            int playerA_maki = 0;
            int playerB_maki = 0;
            int playerC_maki = 0;
            int player_tempura = 0;
            int player_sashimi = 0;
            int player_dumpling = 0;
            int player_wasabi = 0;
            int player_egg = 0;
            int player_salmon = 0;
            int player_squid = 0;
            //get pudding count
            int player_pudding = players[a].getPuddingCount();
            //for calculating pairs and triplets
            int tempura_pairs = 0;
            int sashimi_triplets = 0;
            //scoring
            int tempura_score = 0;
            int sashimi_score = 0;
            int dumpling_score = 0;
            int salmon_score = 0;
            int squid_score = 0;
            int playerA_score = players[a].getScore();
            int playerB_score = players[b].getScore();
            int playerC_score = players[c].getScore();
            //if a player picked up wasabi
            bool wasabi = false;
            //make sure to not double count points
            //if all players are tied for most maki
            bool tied = false;
            //get card info for later conditionals
            for (int j = 0; j < 9; j++) {
                //get maki count
                playerA_card = playerA->at(j);
                playerA_countM = playerA_card->getMakiCount();
                playerA_maki = playerA_maki + playerA_countM;
                playerB_card = playerB->at(j);
                playerB_countM = playerB_card->getMakiCount();
                playerB_maki = playerB_maki + playerB_countM;
                playerC_card = playerC->at(j);
                playerC_countM = playerC_card->getMakiCount();
                playerC_maki = playerC_maki + playerC_countM;
                //score sushi for player a
                cardType = playerA_card->getSushiType();
                if (cardType == "Tempura") {
                    player_tempura++;
                } else if (cardType == "Sashimi") {
                    player_sashimi++;
                } else if (cardType == "Dumpling") {
                    player_dumpling++;
                }  else if (cardType == "Wasabi") {
                    wasabi = true;
                    player_wasabi++;
                } else if (cardType == "Egg-Nigiri") {
                    if (wasabi) {
                        player_egg += 3;
                        player_wasabi--;
                        if (player_wasabi == 0) {
                            wasabi = false;
                        }
                    } else {
                        player_egg++;
                    }
                } else if (cardType == "Salmon-Nigiri") {
                    if (wasabi) {
                        player_salmon += 3;
                        player_wasabi--;
                        if (player_wasabi == 0) {
                            wasabi = false;
                        }
                    } else {
                        player_salmon++;
                    }
                } else if (cardType == "Squid-Nigiri") {
                    if (wasabi) {
                        player_squid += 3;
                        player_wasabi--;
                        if (player_wasabi == 0) {
                            wasabi = false;
                        }
                    } else {
                        player_squid++;
                    }
                } else if (cardType == "Pudding") {
                    player_pudding++;
                }
            }
            //check all maki conditions
            if (playerA_maki > playerB_maki && playerB_maki > playerC_maki) {
                playerA_score+=6;
                playerB_score+=3;
            } else if (playerA_maki > playerC_maki && 
                playerC_maki > playerB_maki) {
                    playerA_score+=6;
                    playerC_score+=3;
            } else if (playerA_maki == playerB_maki && 
                playerA_maki > playerC_maki) {
                    playerA_score+=3;
                    playerB_score+=3;
            } else if (playerA_maki == playerB_maki && 
                playerA_maki == playerC_maki) {
                    if (!tied) {
                        playerA_score+=2;
                        playerB_score+=2;
                        playerC_score+=2;
                        tied = true;
                    }
            } else if (playerA_maki > playerB_maki && 
                playerB_maki == playerC_maki) {
                    playerA_score+=6;
                    playerB_score++;
                    playerC_score++;
            }
            players[b].setScore(playerB_score);
            players[c].setScore(playerC_score);
            //tempura calculation
            tempura_pairs = player_tempura / 2;
            tempura_score = 5 * tempura_pairs;
            //sashimi calculation
            sashimi_triplets = player_sashimi / 3;
            sashimi_score = sashimi_triplets * 10;
            //dumping calculation
            if (player_dumpling == 1) {
                dumpling_score++;
            } else if (player_dumpling == 2) {
                dumpling_score+=3;
            } else if (player_dumpling == 3) {
                dumpling_score+=6;
            } else if (player_dumpling == 4) {
                dumpling_score+=10;
            } else if (player_dumpling >= 5) {
                dumpling_score+=15;
            }
            salmon_score = player_salmon * 2;
            squid_score = player_squid * 3;
            //calculate total score for player a
            playerA_score = playerA_score + tempura_score + sashimi_score + 
            dumpling_score + player_egg + salmon_score + squid_score;
            players[a].setScore(playerA_score);
            //set pudding count
            players[a].setPuddingCount(player_pudding);
        }

        //draw the score
        board.drawScore(players);

        //Prompt to go on to next round
        if(round < 2){
            cout << " End of round! Ready for Round "
                 << round + 2 << " ? (y/n): ";
            cin >> play_on;
            if(play_on != "y"){
                break;
            }
        }    

        //reset for next round
        //erase revealed cards
        Vector *playerOne_revealed;
        Vector *playerTwo_revealed;
        Vector *playerThree_revealed;
        playerOne_revealed = players[0].getRevealedCards();
        playerTwo_revealed = players[1].getRevealedCards();
        playerThree_revealed = players[2].getRevealedCards();

        for (int i = 8; i >= 0; i--) {
            playerOne_revealed->erase(i);
            playerTwo_revealed->erase(i);
            playerThree_revealed->erase(i);
        }
    }

    //score pudding
    int playerA_score;
    int playerB_score;
    int playerC_score;
    int a;
    int b;
    int c;
    for (int i = 0; i < 3; i++) {
        if (i == 0) {
            a = 0;
            b = 1;
            c = 2;
        } else if (i == 1) {
            a = 1;
            b = 2;
            c = 0;
        } else if (i == 2) {
            a = 2;
            b = 0;
            c = 1;
        }
        //get player scores
        playerA_score = players[a].getScore();
        playerB_score = players[b].getScore();
        playerC_score = players[c].getScore();
        //get player pudding counts
        playerA_pudding = players[a].getPuddingCount();
        playerB_pudding = players[b].getPuddingCount();
        playerC_pudding = players[c].getPuddingCount();
        if (playerA_pudding > playerB_pudding && playerB_pudding > playerC_pudding) {
            playerA_score+=6;
            playerC_score-=6;
        } else if (playerA_pudding > playerC_pudding && 
            playerC_pudding > playerB_pudding) {
                playerA_score+=6;
                playerB_score-=6;
        } else if (playerA_pudding == playerB_pudding && 
            playerA_pudding > playerC_pudding) {
                playerA_score+=3;
                playerB_score+=3;
                playerC_score-=6;
        } else if (playerA_pudding == playerB_pudding && 
            playerA_pudding == playerC_pudding) {
                break;
        } else if (playerA_pudding > playerB_pudding && 
            playerB_pudding == playerC_pudding) {
                playerA_score+=6;
                playerB_score-=3;
                playerC_score-=3;
        }
        players[a].setScore(playerA_score);
        players[b].setScore(playerB_score);
        players[c].setScore(playerC_score);
    }

    //determine winner
    int playerA_final;
    int playerB_final;
    int playerC_final;
    int winner;
    for (int i = 0; i < 3; i++) {
        if (i == 0) {
            a = 0;
            b = 1;
            c = 2;
        } else if (i == 1) {
            a = 1;
            b = 2;
            c = 0;
        } else if (i == 2) {
            a = 2;
            b = 0;
            c = 1;
        }
        playerA_final = players[a].getScore();
        playerB_final = players[b].getScore();
        playerC_final = players[c].getScore();
        playerA_pudding = players[a].getPuddingCount();
        playerB_pudding = players[b].getPuddingCount();
        playerC_pudding = players[c].getPuddingCount();
        if (playerA_final > playerB_final && 
            playerA_final > playerC_final) {
            winner = a;
        } else if (playerA_final == playerB_final &&
        playerA_final > playerC_final) {
            if (playerA_pudding > playerB_pudding) {
                winner = a;
            } else if (playerA_pudding < playerB_pudding) {
                winner = b;
            } else {
                winner = -1;
            }
        } else if (playerA_final == playerB_final &&
            playerA_final == playerC_final) {
                if (playerA_pudding > playerB_pudding && 
                    playerA_pudding > playerC_pudding) {
                        winner = a;
                } else if (playerB_pudding > playerC_pudding && 
                    playerB_pudding > playerA_pudding) {
                        winner = b;
                } else if (playerC_pudding > playerB_pudding && 
                    playerC_pudding > playerA_pudding) {
                        winner = c;
                } else {
                    winner = -1;
                }
                break;
        }
    }

    //draw winner
    board.drawWinner(players, winner);
}

//destructor
Game::~Game(){
    /*-----------------------------------------------*/
    /*   TODO (Parts I and II): CLEAN UP THE GAME    */
    /*                                               */
    /*   Make sure you are passing valgrind.         */
    /*-----------------------------------------------*/ 
    for (int i = 0; i < deck.size(); i++) {
        delete deck.at(i);
    }

}
