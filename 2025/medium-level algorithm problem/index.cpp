#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int main()
{
    short sayilar[6][6] = {
        {1, 0, 0, 0, 0, 0}, // 0
        {0, 1, 0, 1, 1, 1}, // 1
        {0, 0, 1, 0, 1, 0}, // 2
        {1, 1, 0, 0, 1, 0}, // 3
        {1, 0, 1, 1, 0, 0}, // 4
        {1, 0, 0, 0, 0, 1}  // 5
                            // 0  1  2  3  4  5
    };
    vector<vector<short>> liste;
    vector<vector<short>> tumListe;
    vector<vector<short>> controlListe;

    short x = 0;
    short y = 0;

    for (short i = 0; i < size(sayilar); i++) // finds the '1's on the edge
    {
        if (sayilar[0][i] == 1)
        {
            liste.push_back({i, 0});
        }
        if (sayilar[i][0] == 1)
        {
            liste.push_back({0, i});
        }
        if (sayilar[5][i] == 1)
        {
            liste.push_back({i, 5});
        }
        if (sayilar[i][5] == 1)
        {
            liste.push_back({5, i});
        }
    }
    while (y < 6) // finds all the '1's
    {
        if (sayilar[y][x] == 1)
        {
            tumListe.push_back({x, y});
        }
        x++;
        if (x == 6)
        {
            x = 0;
            y++;
        }
    }
    controlListe = tumListe;

    for (size_t i = 0; i < size(liste); i++) // Clears the list (deletes duplicate entries)
    {
        for (size_t b = 0; b < size(liste); b++)
        {
            if (liste[i] == liste[b] && i != b)
            {
                liste.erase(liste.begin() + b);
            }
        }
    }
    for (size_t i = 0; i < size(liste); i++) // Lists the 1s to be checked
    {
        for (size_t b = 0; b < size(controlListe); b++)
        {
            if (controlListe[b] == liste[i])
            {
                controlListe.erase(controlListe.begin() + b);
            }
        }
    }

    short controlElemanSayisi;
    short controlEle = size(controlListe);
    do // This is an algorithm that finds the 1s connected to the 1s on the edges. The loop continues until all the 1s connected to the edges have been found.
    {
        controlEle = size(controlListe);
        for (size_t i = 0; i < size(controlListe); i++)
        {
            short x = controlListe[i][0];
            short y = controlListe[i][1];
            for (size_t b = 0; b < size(liste); b++)
            {
                short xx = liste[b][0];
                short yy = liste[b][1];
                if (x == xx && y - 1 == yy)
                {
                    controlListe.erase(controlListe.begin() + i);
                    i--;
                    liste.push_back({x, y});
                    break;
                }
                else if (x == xx && y + 1 == yy)
                {
                    controlListe.erase(controlListe.begin() + i);
                    i--;
                    liste.push_back({x, y});
                    break;
                }
                else if (x + 1 == xx && y == yy)
                {
                    controlListe.erase(controlListe.begin() + i);
                    i--;
                    liste.push_back({x, y});
                    break;
                }
                else if (x - 1 == xx && y == yy)
                {
                    controlListe.erase(controlListe.begin() + i);
                    i--;
                    liste.push_back({x, y});
                    break;
                }
            }
        }
        controlElemanSayisi = size(controlListe);
    } while (controlElemanSayisi != controlEle);

    cout << "KENAR bağlantili olan 1 sayisi : " << size(liste) << endl;
    cout << "DİZİDEKİ toplam 1 sayisi : " << size(tumListe) << endl;
    cout << "HİCBİR baglanti olmayan 1 sayisi : " << size(controlListe) << endl
         << endl;

    for (size_t i = 0; i < size(controlListe); i++) // Converts 1s without edge connections to 0s
    {
        sayilar[controlListe[i][1]][controlListe[i][0]] = 0;
    }

    for (size_t j = 0; j < 6; j++) // prints the sequence
    {
        for (size_t k = 0; k < 6; k++)
        {
            cout << sayilar[j][k] << "  ";
        }
        cout << endl;
    }
}