#include <iostream>
#include <cstdlib>
#include <climits>
#include <limits>
using namespace std;
void computer_move(char *spaces , char player ,char computer);

void draw_board(char *spaces){
    system("clear");
    std::cout << "   |   |   \n";
    std::cout << " " << spaces[0] << " | "<< spaces[1] << " | "<< spaces[2] << " \n";
    std::cout << "___|___|___\n";
    std::cout << "   |   |   \n";
    std::cout << " " << spaces[3] << " | "<< spaces[4] << " | "<< spaces[5] << " \n";
    std::cout << "___|___|___\n";
    std::cout << "   |   |   \n";
    std::cout << " " << spaces[6] << " | "<< spaces[7] << " | "<< spaces[8] << " \n";
    std::cout << "   |   |   \n";
}

void player_move(char *spaces, char player , char computer){
    int number = -1;
    while(!number > 0 || !number <8){
        std::cout << "Enter a spot to place a marker(1-9): ";
        std::cin >> number;
        number--;

        if (spaces[number] == ' '){
            spaces[number] = player;
            break;
        }
        else if(number < 0 || number > 8){
            std::cout << "Please enter a valid number only\n";
        }
        else{
            std::cout << "That spot is already taken , plase pick a different spot\n";
        }

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max() , '\n');
    }
}

bool check_winner(char *spaces , char player){
    draw_board(spaces);
    if(spaces[0] != ' ' && spaces[0] == spaces[1] && spaces[1] == spaces[2]){
        spaces[0] == player ? std::cout << "YOU WON!!!\n" : std::cout << "You lose\n";
    }
    else if(spaces[3] != ' ' && spaces[3] == spaces[4] && spaces[4] == spaces[5]){
        spaces[3] == player ? std::cout << "YOU WON!!!\n" : std::cout << "You lose\n";
    }
    else if(spaces[6] != ' ' && spaces[6] == spaces[7] && spaces[7] == spaces[8]){
        spaces[6] == player ? std::cout << "YOU WON!!!\n" : std::cout << "You lose\n";
    }
    else if(spaces[0] != ' ' && spaces[0] == spaces[3] && spaces[3] == spaces[6]){
        spaces[0] == player ? std::cout << "YOU WON!!!\n" : std::cout << "You lose\n";
    }
    else if(spaces[1] != ' ' && spaces[1] == spaces[4] && spaces[4] == spaces[7]){
        spaces[1] == player ? std::cout << "YOU WON!!!\n" : std::cout << "You lose\n";
    }
    else if(spaces[2] != ' ' && spaces[2] == spaces[5] && spaces[5] == spaces[8]){
        spaces[2] == player ? std::cout << "YOU WON!!!\n" : std::cout << "You lose\n";
    }
    else if(spaces[0] != ' ' && spaces[0] == spaces[4] && spaces[4] == spaces[8]){
        spaces[0] == player ? std::cout << "YOU WON!!!\n" : std::cout << "You lose\n";
    }
    else if(spaces[2] != ' ' && spaces[2] == spaces[4] && spaces[4] == spaces[6]){
        spaces[2] == player ? std::cout << "YOU WON!!!\n" : std::cout << "You lose\n";
    }
    else{
        return false;
    };
    return true;
}

bool check_draw(char *spaces){
    for (int i = 0 ; i < 9 ; i++){
        if(spaces[i] == ' '){
            return false;
        }
    }
    std::cout << "It's a Tie\n";
    return true;
}   

void computer_move(char *spaces , char player ,char computer){
    check_winner(spaces ,player);
    check_draw(spaces);
    srand(time(NULL));
    int number;
    while(true){
        number = rand() % 9;
        if (spaces[number] == ' '){
            spaces[number] = computer;
            break;
        }
    }
    draw_board(spaces);
}




void choose_sign(char &player , char &computer){
    char sign;
    while(true){;
        cout << "Choose your sign( O / X ): "; cin >> sign;
        if(sign == 'O' || sign == 'o' || sign == '0' || sign == 'X' || sign == 'x'){
            if(sign == '0' || sign == 'o' || sign == 'O'){
                player = 'O';
                computer = 'X';
            }
            else{
                player = 'X';
                computer = 'O';
            }
            break;
        }
        else{
            cout << "Invalid input, Try again.\n";
        }
    }
}

void moves(char player ,char computer,  char *spaces){
    if(player == 'X'){
        while(true)
        {
            player_move(spaces , player , computer);
            if(check_winner(spaces , player) || check_draw(spaces)){
                break;
            }
            computer_move(spaces , player , computer);
            if(check_winner(spaces , player) || check_draw(spaces)){
                break;
            }
        }
    }
    else{
        while(true){
            computer_move(spaces , player , computer);
            if(check_winner(spaces , player) || check_draw(spaces)){
                break;
            }
            player_move(spaces , player , computer);
            if(check_winner(spaces , player) || check_draw(spaces)){
                break;
            }
        }
    }
}


int ivaluate(char *spaces , char computer , char player){
    if(spaces[0] != ' ' && spaces[0] == spaces[1] && spaces[1] == spaces[2] && spaces[0] == computer
    || spaces[3] != ' ' && spaces[3] == spaces[4] && spaces[4] == spaces[5] && spaces[3] == computer
    || spaces[6] != ' ' && spaces[6] == spaces[7] && spaces[7] == spaces[8] && spaces[6] == computer
    || spaces[0] != ' ' && spaces[0] == spaces[3] && spaces[3] == spaces[6] && spaces[0] == computer
    || spaces[1] != ' ' && spaces[1] == spaces[4] && spaces[4] == spaces[7] && spaces[1] == computer
    || spaces[2] != ' ' && spaces[2] == spaces[5] && spaces[5] == spaces[8] && spaces[2] == computer
    || spaces[0] != ' ' && spaces[0] == spaces[4] && spaces[4] == spaces[8] && spaces[0] == computer
    || spaces[2] != ' ' && spaces[2] == spaces[4] && spaces[4] == spaces[6] && spaces[2] == computer){
        return INT_MAX;
    }
    else if(spaces[0] != ' ' && spaces[0] == spaces[1] && spaces[1] == spaces[2] && spaces[0] == player
    || spaces[3] != ' ' && spaces[3] == spaces[4] && spaces[4] == spaces[5] && spaces[3] == player
    || spaces[6] != ' ' && spaces[6] == spaces[7] && spaces[7] == spaces[8] && spaces[6] == player
    || spaces[0] != ' ' && spaces[0] == spaces[3] && spaces[3] == spaces[6] && spaces[0] == player
    || spaces[1] != ' ' && spaces[1] == spaces[4] && spaces[4] == spaces[7] && spaces[1] == player
    || spaces[2] != ' ' && spaces[2] == spaces[5] && spaces[5] == spaces[8] && spaces[2] == player
    || spaces[0] != ' ' && spaces[0] == spaces[4] && spaces[4] == spaces[8] && spaces[0] == player
    || spaces[2] != ' ' && spaces[2] == spaces[4] && spaces[4] == spaces[6] && spaces[2] == player){
        return INT_MIN;
    }
    return 0;
}

int main(){
    char player, computer;
    choose_sign(player, computer);
    char spaces[] = {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '};
    draw_board(spaces);
    moves(player, computer,  spaces);
    return 0;
}