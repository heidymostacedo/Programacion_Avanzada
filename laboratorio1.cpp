#include <iostream>
#include <string>

using namespace std;

class Jugador
{
private:
    string nombre;
    char simbolo;

public:
    Jugador(string n, char s)
    {
        nombre = n;
        simbolo = s;
    }

    string getNombre() //obtener
    {
        return nombre;
    }

    char getSimbolo()
    {
        return simbolo;
    }
};

class Tablero
{
private:
    char tablero[3][3];

public:
    Tablero()
    {
        //espacios v
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                tablero[i][j] = '-';
            }
        }
    }
    //espacio que ya no estara v futuramente
    void mostrar() //f, que solo muestra el tablero en pantalla
    {
        cout << endl; //salta una linea 

        for (int i = 0; i < 3; i++)
        {
            cout << " ";
            //como se vera el grafico

            for (int j = 0; j < 3; j++)
            {
                cout << tablero[i][j];

                if (j < 2)
                    cout << " | ";
            }

            cout << endl;

            if (i < 2)
                cout << "---+---+---" << endl;
        }

        cout << endl;
    }

    bool colocar(int fila, int columna, char simbolo) //f  
    {
        if (fila < 0 || fila >= 3 ||
            columna < 0 || columna >= 3)
        {
            return false;
        }

        if (tablero[fila][columna] != '-')
        {
            return false;
        }

        tablero[fila][columna] = simbolo;

        return true;
    }

    bool gano(char s)
    {
        for (int i = 0; i < 3; i++)
        {
            if (tablero[i][0] == s &&
                tablero[i][1] == s &&
                tablero[i][2] == s)
            {
                return true;
            }
        }

        for (int i = 0; i < 3; i++)
        {
            if (tablero[0][i] == s &&
                tablero[1][i] == s &&
                tablero[2][i] == s)
            {
                return true;
            }
        }

        if (tablero[0][0] == s &&
            tablero[1][1] == s &&
            tablero[2][2] == s)
        {
            return true;
        }

        if (tablero[0][2] == s &&
            tablero[1][1] == s &&
            tablero[2][0] == s)
        {
            return true;
        }

        return false;
    }
};

class Juego
{
private:
    Tablero tablero;
    Jugador jugador1;
    Jugador jugador2;

public:
    Juego(string nombre1, string nombre2)
        : jugador1(nombre1, 'X'),
        jugador2(nombre2, 'O')
    {
    }

    void jugar()
    {
        int fila;
        int columna;

        for (int turno = 0; turno < 9; turno++)
        {
            Jugador& jugador =
                (turno % 2 == 0) ? jugador1 : jugador2; // par jugador 1

            tablero.mostrar();

            cout << "Turno de "
                << jugador.getNombre()
                << " (" << jugador.getSimbolo() << ")"
                << endl;

            cout << "Fila: ";
            cin >> fila;

            cout << "Columna: ";
            cin >> columna;

            fila--;
            columna--;

            if (!tablero.colocar(
                fila,
                columna,
                jugador.getSimbolo()))
            {
                cout << "Movimiento no valido." << endl;
                turno--;
                continue;
            }

            if (tablero.gano(jugador.getSimbolo()))
            {
                tablero.mostrar();

                cout << "GANO "
                    << jugador.getNombre()
                    << "!" << endl;

                return;
            }
        }

        tablero.mostrar();

        cout << "EMPATE" << endl;
    }
};

int main() // lo primero que se ejecuta en el juego
{
    string nombre1;
    string nombre2;

    cout << "=== TRES EN RAYA ===" << endl;

    cout << "Nombre jugador 1: ";
    cin >> nombre1;

    cout << "Nombre jugador 2: ";
    cin >> nombre2;

    Juego juego(nombre1, nombre2);

    juego.jugar();

    return 0;
}
