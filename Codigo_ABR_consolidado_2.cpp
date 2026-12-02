#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <cctype>

using namespace std;

// ===== ESTRUCTURA DEL NODO =====
// Cada nodo representa a un miembro en el Arbol Binario de Busqueda (ABB)
// ordenado por ID: IDs menores a la izquierda y mayores a la derecha.
struct Nodo
{
    int ID;
    string nombre;
    string fechaNacimiento;
    string fechaDefuncion;
    char sexo;
    Nodo* izquierda;
    Nodo* derecha;
};

// ===== CREACION DE NODOS =====
// Reserva memoria dinamica y asigna los datos del miembro.
Nodo* crearNodo(int ID, string nombre, string nacimiento, string defuncion, char sexo)
{
    Nodo* nuevo = new Nodo;
    nuevo->ID = ID;
    nuevo->nombre = nombre;
    nuevo->fechaNacimiento = nacimiento;
    nuevo->fechaDefuncion = defuncion;
    nuevo->sexo = sexo;
    nuevo->izquierda = NULL;
    nuevo->derecha = NULL;
    return nuevo;
}

// ===== OPERACIONES DEL ABB =====
// Busca un nodo por su ID aprovechando el orden del ABB.
Nodo* buscarPorID(Nodo* raiz, int IDbuscado)
{
    if (raiz == NULL || raiz->ID == IDbuscado)
        return raiz;
    if (IDbuscado < raiz->ID)
        return buscarPorID(raiz->izquierda, IDbuscado);
    else
        return buscarPorID(raiz->derecha, IDbuscado);
}

// Inserta un nodo segun su ID; si el ID ya existe, libera la memoria duplicada.
Nodo* insertar(Nodo* raiz, Nodo* nuevo)
{
    if (buscarPorID(raiz, nuevo->ID) != NULL)
    {
        cout << "Error: Ya existe un miembro con el ID " << nuevo->ID << ".\n";
        delete nuevo;
        return raiz;
    }
    if (raiz == NULL)
        return nuevo;
    if (nuevo->ID < raiz->ID)
        raiz->izquierda = insertar(raiz->izquierda, nuevo);
    else
        raiz->derecha = insertar(raiz->derecha, nuevo);
    return raiz;
}

// Crea el arbol con los valores numericos de la imagen:
// 50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 65, 75, 90
void crearArbolDesdeImagen(Nodo*& raiz)
{
    raiz = insertar(raiz, crearNodo(50, "Carlos",    "10-05-1950", "no",         'M'));
    raiz = insertar(raiz, crearNodo(30, "Ana",       "22-08-1975", "no",         'F'));
    raiz = insertar(raiz, crearNodo(70, "Luis",      "03-01-1978", "no",         'M'));
    raiz = insertar(raiz, crearNodo(20, "Sofia",     "14-11-2000", "no",         'F'));
    raiz = insertar(raiz, crearNodo(40, "Mateo",     "29-03-2003", "no",         'M'));
    raiz = insertar(raiz, crearNodo(60, "Elena",     "19-07-2001", "12-02-2022", 'F'));
    raiz = insertar(raiz, crearNodo(80, "Diego",     "08-09-2005", "no",         'M'));
    raiz = insertar(raiz, crearNodo(10, "Lucia",     "11-02-2015", "no",         'F'));
    raiz = insertar(raiz, crearNodo(25, "Bruno",     "04-06-2016", "no",         'M'));
    raiz = insertar(raiz, crearNodo(35, "Valeria",   "17-09-2017", "no",         'F'));
    raiz = insertar(raiz, crearNodo(65, "Gabriel",   "23-12-2018", "no",         'M'));
    raiz = insertar(raiz, crearNodo(75, "Camila",    "09-04-2019", "no",         'F'));
    raiz = insertar(raiz, crearNodo(90, "Sebastian", "30-10-2020", "no",         'M'));
}

// Convierte el ID del nodo a texto o devuelve "null" si es NULL (compatible con C++98+).
string etiquetaNodo(Nodo* n)
{
    if (n == NULL)
        return "null";

    int num = n->ID;
    if (num == 0) return "0";
    string cad = "";
    while (num > 0)
    {
        cad = char('0' + (num % 10)) + cad;
        num /= 10;
    }
    return cad;
}

// ===== VISUALIZACION DEL ARBOL CON RAMAS '/' Y '\' =====
// Dibuja el arbol de arriba hacia abajo con '/' y '\' y muestra "null" si falta un hijo.
void mostrarArbolGrafico(Nodo* raiz)
{
    if (raiz == NULL)
    {
        cout << "  (Arbol vacio)\n";
        return;
    }

    Nodo* n1L = raiz->izquierda;
    Nodo* n1R = raiz->derecha;

    Nodo* n2LL = (n1L != NULL) ? n1L->izquierda : NULL;
    Nodo* n2LR = (n1L != NULL) ? n1L->derecha   : NULL;
    Nodo* n2RL = (n1R != NULL) ? n1R->izquierda : NULL;
    Nodo* n2RR = (n1R != NULL) ? n1R->derecha   : NULL;

    Nodo* n3LLL = (n2LL != NULL) ? n2LL->izquierda : NULL;
    Nodo* n3LLR = (n2LL != NULL) ? n2LL->derecha   : NULL;
    Nodo* n3LRL = (n2LR != NULL) ? n2LR->izquierda : NULL;
    Nodo* n3LRR = (n2LR != NULL) ? n2LR->derecha   : NULL;
    Nodo* n3RLL = (n2RL != NULL) ? n2RL->izquierda : NULL;
    Nodo* n3RLR = (n2RL != NULL) ? n2RL->derecha   : NULL;
    Nodo* n3RRL = (n2RR != NULL) ? n2RR->izquierda : NULL;
    Nodo* n3RRR = (n2RR != NULL) ? n2RR->derecha   : NULL;

    // Nivel 0
    cout << "                        " << etiquetaNodo(raiz) << "\n";
    cout << "                       / \\\n";
    cout << "                      /   \\\n";

    // Nivel 1
    cout << "                    " << etiquetaNodo(n1L) << "     " << etiquetaNodo(n1R) << "\n";
    cout << "                   / \\       / \\\n";
    cout << "                  /   \\     /   \\\n";

    // Nivel 2
    cout << "                "
         << etiquetaNodo(n2LL) << "   " << etiquetaNodo(n2LR) << " "
         << etiquetaNodo(n2RL) << "   " << etiquetaNodo(n2RR) << "\n";
    cout << "               / \\   / \\ / \\   / \\\n";

    // Nivel 3
    cout << "             "
         << etiquetaNodo(n3LLL) << " " << etiquetaNodo(n3LLR) << " "
         << etiquetaNodo(n3LRL) << " " << etiquetaNodo(n3LRR) << " "
         << etiquetaNodo(n3RLL) << " " << etiquetaNodo(n3RLR) << " "
         << etiquetaNodo(n3RRL) << " " << etiquetaNodo(n3RRR) << "\n";

    // Referencia de nombres asociada a cada ID
    cout << "\nMiembros registrados:\n";
    cout << "  ID 50: Carlos | ID 30: Ana | ID 70: Luis | ID 20: Sofia | ID 40: Mateo\n";
    cout << "  ID 60: Elena  | ID 80: Diego | ID 10: Lucia | ID 25: Bruno | ID 35: Valeria\n";
    cout << "  ID 65: Gabriel | ID 75: Camila | ID 90: Sebastian\n";
}

// ===== RECORRIDOS DEL ARBOL (SOLO SE EJECUTAN DESDE EL MENU) =====
void imprimirLineaMiembro(Nodo* nodo)
{
    cout << "  - [ID: " << nodo->ID << "] " << nodo->nombre
         << " | Nac: " << nodo->fechaNacimiento
         << " | Sexo: " << nodo->sexo;
    if (nodo->fechaDefuncion == "no" || nodo->fechaDefuncion == "NO")
        cout << " | Estado: Vivo\n";
    else
        cout << " | Def: " << nodo->fechaDefuncion << "\n";
}

void recolectarInorden(Nodo* raiz, vector<int>& ids)
{
    if (raiz == NULL) return;
    recolectarInorden(raiz->izquierda, ids);
    ids.push_back(raiz->ID);
    recolectarInorden(raiz->derecha, ids);
}

void recolectarPreorden(Nodo* raiz, vector<int>& ids)
{
    if (raiz == NULL) return;
    ids.push_back(raiz->ID);
    recolectarPreorden(raiz->izquierda, ids);
    recolectarPreorden(raiz->derecha, ids);
}

void recolectarPostorden(Nodo* raiz, vector<int>& ids)
{
    if (raiz == NULL) return;
    recolectarPostorden(raiz->izquierda, ids);
    recolectarPostorden(raiz->derecha, ids);
    ids.push_back(raiz->ID);
}

void imprimirFlechas(const string& titulo, const vector<int>& ids)
{
    cout << "Recorrido con flechas (" << titulo << "):\n";
    for (size_t i = 0; i < ids.size(); i++)
    {
        cout << ids[i];
        if (i + 1 < ids.size()) cout << " -> ";
    }
    cout << "\n\n";
}

// Inorden: 1. Hijo izquierdo -> 2. Raiz -> 3. Hijo derecho.
void inorden(Nodo* raiz)
{
    vector<int> ids;
    recolectarInorden(raiz, ids);
    imprimirFlechas("Inorden", ids);

    if (raiz != NULL)
    {
        inorden(raiz->izquierda);
        imprimirLineaMiembro(raiz);
        inorden(raiz->derecha);
    }
}

// Preorden: 1. Raiz -> 2. Hijo izquierdo -> 3. Hijo derecho.
void preorden(Nodo* raiz)
{
    vector<int> ids;
    recolectarPreorden(raiz, ids);
    imprimirFlechas("Preorden", ids);

    if (raiz != NULL)
    {
        imprimirLineaMiembro(raiz);
        preorden(raiz->izquierda);
        preorden(raiz->derecha);
    }
}

// Postorden: 1. Hijo izquierdo -> 2. Hijo derecho -> 3. Raiz.
void postorden(Nodo* raiz)
{
    vector<int> ids;
    recolectarPostorden(raiz, ids);
    imprimirFlechas("Postorden", ids);

    if (raiz != NULL)
    {
        postorden(raiz->izquierda);
        postorden(raiz->derecha);
        imprimirLineaMiembro(raiz);
    }
}

// ===== CONSULTAS AUXILIARES =====
void mostrarMiembro(Nodo* nodo)
{
    if (nodo != NULL)
    {
        cout << "\n--- Miembro encontrado ---\n";
        cout << "ID: " << nodo->ID << endl;
        cout << "Nombre: " << nodo->nombre << endl;
        cout << "Fecha de nacimiento: " << nodo->fechaNacimiento << endl;
        if (nodo->fechaDefuncion == "no" || nodo->fechaDefuncion == "NO")
            cout << "Estado: Vivo (sin fecha de defuncion)\n";
        else
            cout << "Fecha de defuncion: " << nodo->fechaDefuncion << endl;
        cout << "Sexo: " << nodo->sexo << endl;
    }
    else
    {
        cout << "Miembro no encontrado.\n";
    }
}

Nodo* buscarPadre(Nodo* raiz, int id, Nodo* padre)
{
    if (raiz == NULL)
        return NULL;
    if (raiz->ID == id)
        return padre;
    if (id < raiz->ID)
        return buscarPadre(raiz->izquierda, id, raiz);
    else
        return buscarPadre(raiz->derecha, id, raiz);
}

void mostrarHijos(Nodo* miembro)
{
    if (miembro == NULL)
        return;

    cout << "\n-- Hijos en el arbol --\n";
    if (miembro->izquierda != NULL)
        cout << "  - Rama izquierda (ID menor): " << miembro->izquierda->nombre
             << " (ID: " << miembro->izquierda->ID << ")\n";
    if (miembro->derecha != NULL)
        cout << "  - Rama derecha (ID mayor): " << miembro->derecha->nombre
             << " (ID: " << miembro->derecha->ID << ")\n";
    if (miembro->izquierda == NULL && miembro->derecha == NULL)
        cout << "  - No tiene hijos registrados.\n";
}

void mostrarHermanosYTios(Nodo* raiz, Nodo* miembro, Nodo* padre)
{
    cout << "\n-- Hermanos (mismo nodo padre) --\n";
    if (padre == NULL)
    {
        cout << "  - Es la raiz del arbol, no tiene hermanos.\n";
    }
    else
    {
        bool hayHermano = false;
        if (padre->izquierda != NULL && padre->izquierda->ID != miembro->ID)
        {
            cout << "  - Hermano/a: " << padre->izquierda->nombre
                 << " (ID: " << padre->izquierda->ID << ")\n";
            hayHermano = true;
        }
        if (padre->derecha != NULL && padre->derecha->ID != miembro->ID)
        {
            cout << "  - Hermano/a: " << padre->derecha->nombre
                 << " (ID: " << padre->derecha->ID << ")\n";
            hayHermano = true;
        }
        if (!hayHermano)
            cout << "  - No tiene hermanos registrados.\n";
    }

    cout << "\n-- Abuelo y tios en el arbol --\n";
    if (padre == NULL)
    {
        cout << "  - No aplica (es la raiz).\n";
        return;
    }

    Nodo* abuelo = buscarPadre(raiz, padre->ID, NULL);
    if (abuelo == NULL)
    {
        cout << "  - Abuelo en el arbol: No tiene (su padre es la raiz).\n";
        cout << "  - Tios en el arbol: No tiene.\n";
        return;
    }

    cout << "  - Abuelo en el arbol: " << abuelo->nombre << " (ID: " << abuelo->ID << ")\n";

    bool hayTio = false;
    if (abuelo->izquierda != NULL && abuelo->izquierda->ID != padre->ID)
    {
        cout << "  - Tio/a: " << abuelo->izquierda->nombre
             << " (ID: " << abuelo->izquierda->ID << ")\n";
        hayTio = true;
    }
    if (abuelo->derecha != NULL && abuelo->derecha->ID != padre->ID)
    {
        cout << "  - Tio/a: " << abuelo->derecha->nombre
             << " (ID: " << abuelo->derecha->ID << ")\n";
        hayTio = true;
    }
    if (!hayTio)
        cout << "  - Tios en el arbol: No tiene registrados.\n";
}

void mostrarDescendientes(Nodo* nodo, int nivel)
{
    if (nodo == NULL)
        return;

    if (nodo->izquierda != NULL)
    {
        for (int i = 0; i < nivel; i++) cout << "  ";
        cout << "-> Hijo izq (nivel " << nivel << "): " << nodo->izquierda->nombre
             << " (ID: " << nodo->izquierda->ID << ")\n";
        mostrarDescendientes(nodo->izquierda, nivel + 1);
    }
    if (nodo->derecha != NULL)
    {
        for (int i = 0; i < nivel; i++) cout << "  ";
        cout << "-> Hijo der (nivel " << nivel << "): " << nodo->derecha->nombre
             << " (ID: " << nodo->derecha->ID << ")\n";
        mostrarDescendientes(nodo->derecha, nivel + 1);
    }
}

void liberarArbol(Nodo* raiz)
{
    if (raiz == NULL)
        return;
    liberarArbol(raiz->izquierda);
    liberarArbol(raiz->derecha);
    delete raiz;
}

void buscarMiembro(Nodo* raiz)
{
    int id;
    cout << "Ingrese ID a buscar: ";
    cin >> id;
    Nodo* resultado = buscarPorID(raiz, id);
    mostrarMiembro(resultado);
}

void mostrarParentescos(Nodo* raiz)
{
    int id;
    cout << "Ingrese ID para ver sus relaciones en el arbol: ";
    cin >> id;

    Nodo* miembro = buscarPorID(raiz, id);
    if (miembro == NULL)
    {
        cout << "Miembro no encontrado.\n";
        return;
    }

    cout << "\n========================================\n";
    cout << "RELACIONES DE: " << miembro->nombre << " (ID: " << miembro->ID << ")\n";
    cout << "========================================\n";

    cout << "-- Padre en el arbol --\n";
    Nodo* padre = buscarPadre(raiz, id, NULL);
    if (padre != NULL)
        cout << "  - Padre: " << padre->nombre << " (ID: " << padre->ID << ")\n";
    else
        cout << "  - No tiene padre (este miembro es la raiz del arbol).\n";

    mostrarHijos(miembro);
    mostrarHermanosYTios(raiz, miembro, padre);
}

void mostrarDescendencia(Nodo* raiz)
{
    int id;
    cout << "Ingrese ID para ver sus descendientes: ";
    cin >> id;

    Nodo* miembro = buscarPorID(raiz, id);
    if (miembro == NULL)
    {
        cout << "Miembro no encontrado.\n";
        return;
    }

    cout << "\nDescendientes de " << miembro->nombre << " (ID: " << miembro->ID << "):\n";
    if (miembro->izquierda == NULL && miembro->derecha == NULL)
        cout << "  - No tiene descendientes registrados.\n";
    else
        mostrarDescendientes(miembro, 1);
}

int main()
{
    Nodo* raiz = NULL;

    // 1. Crear el arbol con los valores de la imagen
    crearArbolDesdeImagen(raiz);

    // 2. Al iniciar, mostrar SOLO el arbol con ramas '/' y '\'
    cout << "=== ARBOL GRAFICO (VALORES DE LA IMAGEN) ===\n\n";
    mostrarArbolGrafico(raiz);

    // 3. Esperar Enter antes de mostrar el menu
    cout << "\nPresione Enter para acceder al menu...";
    cin.get();

    // 4. Menu (recorridos y consultas aparecen solo al usar el menu)
    int opcion;
    do
    {
        cout << "\n===== MENU ARBOL GENEALOGICO (ABB) =====\n";
        cout << "1. Mostrar arbol grafico\n";
        cout << "2. Buscar miembro por ID\n";
        cout << "3. Mostrar parentescos\n";
        cout << "4. Mostrar descendientes\n";
        cout << "5. Recorrido Inorden\n";
        cout << "6. Recorrido Preorden\n";
        cout << "7. Recorrido Postorden\n";
        cout << "8. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error: Ingrese un numero valido.\n";
            continue;
        }

        switch (opcion)
        {
            case 1:
                cout << "\n--- Arbol grafico ---\n\n";
                mostrarArbolGrafico(raiz);
                break;
            case 2:
                buscarMiembro(raiz);
                break;
            case 3:
                mostrarParentescos(raiz);
                break;
            case 4:
                mostrarDescendencia(raiz);
                break;
            case 5:
                cout << "\n--- Recorrido Inorden (Izq -> Raiz -> Der) ---\n";
                inorden(raiz);
                break;
            case 6:
                cout << "\n--- Recorrido Preorden (Raiz -> Izq -> Der) ---\n";
                preorden(raiz);
                break;
            case 7:
                cout << "\n--- Recorrido Postorden (Izq -> Der -> Raiz) ---\n";
                postorden(raiz);
                break;
            case 8:
                cout << "Liberando memoria y saliendo...\n";
                break;
            default:
                cout << "Error: Opcion invalida.\n";
        }
    } while (opcion != 8);

    liberarArbol(raiz);
    raiz = NULL;

    return 0;
}
