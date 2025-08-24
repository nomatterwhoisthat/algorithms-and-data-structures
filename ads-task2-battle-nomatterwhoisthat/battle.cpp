#include<iostream>
#include<fstream>
#include "ring_buf.h"
#include "stack.h"
const int MAX = 1000000;
bool is_first_player_winning(int first_player_card, int second_player_card) {
    return (first_player_card == 2 && second_player_card == 14) || ((second_player_card != 2 || first_player_card != 14) && (first_player_card > second_player_card));
}
bool is_second_player_winning(int first_player_card, int second_player_card) {
    return (first_player_card == 14 && second_player_card == 2) || ((second_player_card != 14 || first_player_card != 2) && (first_player_card < second_player_card));
}
void handle_draw(Ring<int>& first_player, Ring<int>& second_player, int& first_player_card, int& second_player_card, int& count) {
    Stack<int>deck(52);
    deck.push(second_player_card);
    deck.push(first_player_card);
    // deck.print();
    while (count != MAX && !first_player.isEmpty() && !second_player.isEmpty()) {
        int first_player_dispute_card = first_player.pop();
        int second_player_dispute_card = second_player.pop();
        deck.push(second_player_dispute_card);
        deck.push(first_player_dispute_card);
        if (is_first_player_winning(first_player_dispute_card, second_player_dispute_card)) {
            int size = deck.size();
            for (int i = 0; i < size; ++i) {
                int winner_card = deck.pop();
                first_player.push(winner_card);
            }
            //  first_player.print();
        }
        else  if (is_second_player_winning(first_player_dispute_card, second_player_dispute_card)) {
            int size = deck.size();
            for (int i = 0; i < size; ++i) {
                int winner_card = deck.pop();
                second_player.push(winner_card);
            }
            //second_player.print();
        }
        else {
            ++count;
            continue;
        }
        break;
    }
}

void print_res(Ring<int> first_player, Ring<int> second_player) {
    int count = 0;
    while (count != MAX && !first_player.isEmpty() && !second_player.isEmpty()) {
        int first_player_card = first_player.pop();
        int second_player_card = second_player.pop();
        if (is_first_player_winning(first_player_card, second_player_card)) {
            first_player.push(first_player_card);
            first_player.push(second_player_card);
        }
        else if (is_second_player_winning(first_player_card, second_player_card)) {
            second_player.push(first_player_card);
            second_player.push(second_player_card);
        }
        else {
            handle_draw(first_player, second_player, first_player_card, second_player_card, count);
        }
        ++count;
    }
    if (first_player.isEmpty() && second_player.isEmpty()) {
        std::cout << "draw";
    }
    else if (second_player.isEmpty()) {
        std::cout << "first";
    }
    else if (first_player.isEmpty()) {
        std::cout << "second";
    }
    else if (count == MAX) {
        std::cout << "unknown";
    }

}

int char_to_int(char ch) {
    if (ch >= '0' && ch <= '9') {
        return ch - '0';
    }
    if (ch == 'J') {
        return 11;
    }
    if (ch == 'Q') {
        return 12;
    }
    if (ch == 'K') {
        return 13;
    }
    if (ch == 'A') {
        return 14;
    }
    return 0;
}


int main(int argc, char* argv[]) {
    const int CARD_NUMBER = 52;
    const int PLAYER_CARD_NUMBER = 26;
    char input_file[256];
    /*if (argc > 1)
    {
       strcpy_s(input_file, argv[1]);
    }
    else
    {
        std::cout << "Input filename: ";
        std::cin.getline(input_file, 256);
    }*/

    std::ifstream in_file(argv[1]);
    if (!in_file)
    {
        std::cerr << "Can not open file" << std::endl;
        return 1;
    }
    Ring<int>first_player(CARD_NUMBER);
    Ring<int>second_player(CARD_NUMBER);
    Stack<int> first_deck(PLAYER_CARD_NUMBER);
    Stack<int> second_deck(PLAYER_CARD_NUMBER);
    for (int i = 0; i < CARD_NUMBER; ++i) {
        in_file.getline(input_file, 256);
        if (i < PLAYER_CARD_NUMBER) {
            if (input_file[0] == '1' && input_file[1] == '0') {
                first_deck.push(10);
            }
            else {
                first_deck.push(char_to_int(input_file[0]));
            }
        }
        else {
            if (input_file[0] == '1' && input_file[1] == '0') {
                second_deck.push(10);
            }
            else {
                second_deck.push(char_to_int(input_file[0]));
            }
        }
    }
    //first_deck.print();
    for (int i = 0; i < CARD_NUMBER; ++i) {
        if (i < PLAYER_CARD_NUMBER) {
            first_player.push(first_deck.pop());
        }
        else {
            second_player.push(second_deck.pop());
        }
    }

    /*first_player.print();
    second_player.print();*/
    print_res(first_player, second_player);
    in_file.close();
    return 0;
}
