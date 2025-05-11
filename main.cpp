// #include <iostream>
// #include <iomanip>
// #include <string>
// #include <vector>
// #include <fstream>
// #include <set>
// #include <map>

// //ACUERDATE QUE ES MIN HEAP 
// using namespace std;

// struct Tarea
// {
//     string task;
//     int dificultad;
//     char nota;
//     int fecha;
//     bool tareaCompletada;
//     int prioridad;
//     string clase;
    
    
//     Tarea(string _tarea = "", int _dificultad = 0, char _nota = '\0', int _fecha = 0, bool tarea_Completada = false, int _prioridad = 0, string _clase = "")
//     : task(_tarea), dificultad(_dificultad), nota(_nota), fecha(_fecha), tareaCompletada(tarea_Completada), prioridad(_prioridad), clase(_clase) {}

//     Tarea(const Tarea& other) : task(other.task), prioridad(other.prioridad), nota(other.nota), fecha(other.fecha), tareaCompletada(other.tareaCompletada), dificultad(other.dificultad), clase(other.clase) {}

//     Tarea& operator=(const Tarea& other) 
//     {
//         if (this != &other) 
//         {
//             task = other.task;
//             nota = other.nota;
//             fecha = other.fecha;
//             tareaCompletada = other.tareaCompletada;
//             dificultad = other.dificultad;
//             prioridad = other.prioridad;
//             clase = other.clase;
//         }
//         return *this;
//     }

//     bool operator==(const Tarea& other) const 
//     {
//         if(task == other.task && clase == other.clase)
//         {return true;}

//         else 
//         {return false;}
        
//     }

//     friend ostream& operator<<(ostream& out, const Tarea& t)
//     {
//         out << "Clase: " << t.clase << "\nTarea: " << t.task << "\nDificultad: " << t.dificultad << "\nNota: " << t.nota << "\nFecha: " << t.fecha << "\nCompletada: " << (t.tareaCompletada ? "Sí" : "No") << "\nPrioridad: " << t.prioridad << "\n";
//         return out;
//     }

//     bool operator<(const Tarea& other) const 
//     {
//         return (prioridad < other.prioridad);
//     }

//     bool operator>(const Tarea& other) const 
//     {
//         return (prioridad > other.prioridad);
//     }

// };

// template<typename object>
// class PriorityQueue 
// {
    
//     public:

//         // Constructor
//         PriorityQueue() 
//         {
//             array.resize(5);
//             SizeDelArreglo = 5;
//             Conteo = 0;
//         }

//         // Destructor
//         ~PriorityQueue() = default;

//         // Copy Constructor
//         PriorityQueue(const PriorityQueue& cpy)
//         {
//             Conteo = cpy.Conteo;
//             array = cpy.array;
//             SizeDelArreglo = cpy.SizeDelArreglo;
//         }

//         // Move Constructor
//         PriorityQueue(PriorityQueue&& other)
//         {
//             Conteo = other.Conteo;
//             array = std::move(other.array);
//             other.Conteo = 0;
//             SizeDelArreglo = other.SizeDelArreglo;
//         }

//         // Move Assignment Operator
//         PriorityQueue& operator=(PriorityQueue&& other)
//         {
//             if (this != &other)
//             {
//                 SizeDelArreglo = other.SizeDelArreglo;
//                 Conteo = other.Conteo;
//                 array = std::move(other.array);
//                 other.Conteo = 0;
//             }
//             return *this;
//         }

//         void insertar(map<string, set<Tarea>> clases)
//         {
//             Tarea valornuevo;
//             string clase;

//             cout << "¿Cuantas tareas desea agregar?: ";
//             int cantidad;
//             cin >> cantidad;
//             cin.ignore();

//             for (int i = 0; i < cantidad; ++i) {
//                 cout << "\n--- Tarea #" << (i + 1) << " ---\n";

//             cout << "\nInserte detalles de la tarea porfavor:\n " << endl;

//             cout << "¿Para que clase es esta tarea?: ";
//             getline(cin, valornuevo.clase);

//             cout << "Diga el nombre de la tarea: ";
//             getline(cin, valornuevo.task);

//             cout << "Diga la dificultad de la Tarea: ";
//             cin >> valornuevo.dificultad;
//             cin.ignore();

//             cout << "Diga cuantos dias faltan para la entrega de la tarea: ";
//             cin >> valornuevo.fecha;
//             cin.ignore();

//             valornuevo.prioridad = (valornuevo.fecha * 100) + valornuevo.dificultad;

//             insert(valornuevo);

//             clases[clase].insert(valornuevo);
//         }
//     }

        
//         void insert(const object &x) 
//         {

//             if( Conteo == SizeDelArreglo - 1) 
//             {
//                 array.resize(array.size() * 2);
//                 SizeDelArreglo *= 2;
//             }

//             // Percolate up
//             int hole = ++Conteo;
//             object copy = x;

//             array[0] = std::move(copy);

//             for(; x < array[hole / 2]; hole /= 2) 
//             {
//                 array[hole] = std::move(array[hole / 2]);
//             }

//             array[hole] = std::move(array[0]);
//         }

//         //saber si el arreglo tiene el elemento
//         bool contain(const object &x)
//         {
//             for(int i = 1; i <= Conteo ; i++)  
//             {
//                 if (array[i] == x)
//                 {
//                     return true;
//                 }
                
//             }

//             return false;
//         }


//         // Delete min copia el primer elemento y lo saca del vector y lo devuelve
//         // mezcla entre find min y delete min
//         object deleteMin()
//         {
//             if( isEmpty( ) )
//             {
//                 throw runtime_error("No hay mas elementos");
//             }

//             object minitem = array[1];

//             array[1] = std::move(array[Conteo--]);
//             PercolateDown( 1 );

//             return (minitem);
//         }

//         // verificar si esta vacio el arreglo
//         bool isEmpty() const 
//         {
//             if (Conteo == 0)
//             {return true;}
            
//             else 
//             {return false;}
//         }
        
//         void deleteElement(const object &x) 
//         {
//             for (int i = 1; i <= Conteo; ++i) 
//             {
//                 if (array[i] == x) {
//                     array[i] = std::move(array[Conteo--]);
//                     PercolateDown(i);
//                     return;
//                 }
//             }
//             cout << "Tarea no encontrada." << endl;
//         }

//         void printQueueOrdenado() 
//         {
//             PriorityQueue<object> copia = *this;

//             while (!copia.isEmpty()) 
//             {
//                 cout << copia.deleteMin() << endl;
//             }
//         }

//         auto extractQueueOrdenado() 
//         {
//             PriorityQueue<object> copia = *this;
//             vector<Tarea> ordered;
//             while (!copia.isEmpty()) 
//             {
//                 ordered.push_back(copia.deleteMin());
//             }

//             return ordered;
//         }
        
//         void mostrarMenu() {
//             cout << "\n========= MENU DE TAREAS =========" << endl;
//             cout << "1. Agregar tarea" << endl;
//             cout << "2. Mostrar tareas por clase" << endl;
//             cout << "3. Verificar si existe una tarea" << endl;
//             cout << "4. Marcar tarea como completada" << endl;
//             cout << "5. Salir" << endl;
//             cout << "Seleccione una opcion: ";
//         }

//     private :

//         int SizeDelArreglo;
//         int Conteo;
//         vector<object> array;
//         map<string,set<string>> cursos;

//         void PercolateDown(int hole) 
//         {
//             object tmp = std::move(array[hole]);
//             int child;

//             for(; hole * 2 <= Conteo; hole = child) 
//             {
//                 child = hole * 2; 

//                 if (child != Conteo && array[child + 1] < array[child])
//                 {  
//                     ++child;
//                 }
            
//                 if (array[child] < tmp)
//                 {
//                     array[hole] = std::move(array[child]);
//                 }

//                 else
//                 {
//                     break;
//                 } 
//             } 

//             array[hole] = std::move(tmp);
//         }

// };

// int main()
// {
//     int opcion;
//     char find;
//     int cant_Tareas;
//     Tarea buscar;

//     PriorityQueue<Tarea> pq;
//     map<string, set<Tarea>> clases;

//     do {
//         pq.mostrarMenu();
//         cin >> opcion;
//         cin.ignore();

//         switch(opcion) {
//             case 1:
//                 pq.insertar(clases);
//                 break;
//             case 2:
//                 pq.printQueueOrdenado();
//                 break;
//             case 3:
//                 cout << "Ingresa el nombre de la tarea que quieres buscar: ";
//                 getline(cin, buscar.task);

//                 cout << "Ingresa el nombre de la clase de la tarea: ";
//                 getline(cin, buscar.clase);

//                 if (pq.contain(buscar)) {
//                     cout << "La tarea esta en la lista." << endl;
//                     }
//                 else {
//                     cout << "La tarea NO esta en la lista." << endl;
//                     }
//                 break;
//             case 5:
//                 cout << "Gracias por usar el sistema de tareas. ¡Hasta luego!" << endl;
//                 break;
    
        
        

//         // cout << "¿La tarea está completada? (1 = Sí, 0 = No): ";
//         // cin >> valornuevo.tareaCompletada;
//         // cin.ignore();

//         // cout << "Nota estimada (A, B, C...): ";
//         // cin >> valornuevo.nota;
//         // cin.ignore();
//         }

//     } while (opcion != 5);
    
//     return 0;
// }


#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <fstream>
#include <set>
#include <map>

//ACUERDATE QUE ES MIN HEAP 
using namespace std;

struct Tarea
{
    string task;
    int dificultad;
    char nota;
    int fecha;
    bool tareaCompletada;
    int prioridad;
    string clase;
    
    
    Tarea(string _tarea = "", int _dificultad = 0, char _nota = '\0', int _fecha = 0, bool tarea_Completada = false, int _prioridad = 0, string _clase = "")
    : task(_tarea), dificultad(_dificultad), nota(_nota), fecha(_fecha), tareaCompletada(tarea_Completada), prioridad(_prioridad), clase(_clase) {}

    Tarea(const Tarea& other) : task(other.task), prioridad(other.prioridad), nota(other.nota), fecha(other.fecha), tareaCompletada(other.tareaCompletada), dificultad(other.dificultad), clase(other.clase) {}

    Tarea& operator=(const Tarea& other) 
    {
        if (this != &other) 
        {
            task = other.task;
            nota = other.nota;
            fecha = other.fecha;
            tareaCompletada = other.tareaCompletada;
            dificultad = other.dificultad;
            prioridad = other.prioridad;
            clase = other.clase;
        }
        return *this;
    }

    bool operator==(const Tarea& other) const 
    {
        if(task == other.task && clase == other.clase)
        {return true;}

        else 
        {return false;}
        
    }

    friend ostream& operator<<(ostream& out, const Tarea& t)
    {
        out << "Clase: " << t.clase << "\nTarea: " << t.task << "\nDificultad: " << t.dificultad << "\nNota: " << t.nota << "\nFecha: " << t.fecha << "\nCompletada: " << (t.tareaCompletada ? "Sí" : "No") << "\nPrioridad: " << t.prioridad << "\n";
        return out;
    }

    bool operator<(const Tarea& other) const 
    {
        return (prioridad < other.prioridad);
    }

    bool operator>(const Tarea& other) const 
    {
        return (prioridad > other.prioridad);
    }

};

template<typename object>
class PriorityQueue 
{
    
    public:

        // Constructor
        PriorityQueue() 
        {
            array.resize(5);
            SizeDelArreglo = 5;
            Conteo = 0;
        }

        // Destructor
        ~PriorityQueue() = default;

        // Copy Constructor
        PriorityQueue(const PriorityQueue& cpy)
        {
            Conteo = cpy.Conteo;
            array = cpy.array;
            SizeDelArreglo = cpy.SizeDelArreglo;
        }

        // Move Constructor
        PriorityQueue(PriorityQueue&& other)
        {
            Conteo = other.Conteo;
            array = std::move(other.array);
            other.Conteo = 0;
            SizeDelArreglo = other.SizeDelArreglo;
        }

        // Move Assignment Operator
        PriorityQueue& operator=(PriorityQueue&& other)
        {
            if (this != &other)
            {
                SizeDelArreglo = other.SizeDelArreglo;
                Conteo = other.Conteo;
                array = std::move(other.array);
                other.Conteo = 0;
            }
            return *this;
        }

        void insertar(map<string, set<Tarea>>& clases)
        {
            Tarea valornuevo;
            string clase;

            
            cout << "¿Cuantas tareas desea agregar?: ";
            int cantidad;
            cin >> cantidad;
            cin.ignore();

            for (int i = 0; i < cantidad; ++i) {

            cout << "\n--- Tarea #" << (i + 1) << " ---\n";

            cout << "\nInserte detalles de la tarea porfavor:\n " << endl;

            cout << "¿Para que clase es esta tarea?: ";
            getline(cin, valornuevo.clase);

            cout << "Diga el nombre de la tarea: ";
            getline(cin, valornuevo.task);

            cout << "Diga la dificultad de la Tarea: ";
            cin >> valornuevo.dificultad;
            cin.ignore();

            cout << "Diga cuantos dias faltan para la entrega de la tarea: ";
            cin >> valornuevo.fecha;
            cin.ignore();

            valornuevo.prioridad = (valornuevo.fecha * 100) + valornuevo.dificultad;

            insert(valornuevo);

            clases[valornuevo.clase].insert(valornuevo);
            }
        }

        
        void insert(const object &x) 
        {

            if( Conteo == SizeDelArreglo - 1) 
            {
                array.resize(array.size() * 2);
                SizeDelArreglo *= 2;
            }

            // Percolate up
            int hole = ++Conteo;
            object copy = x;

            array[0] = std::move(copy);

            for(; x < array[hole / 2]; hole /= 2) 
            {
                array[hole] = std::move(array[hole / 2]);
            }

            array[hole] = std::move(array[0]);
        }

        //saber si el arreglo tiene el elemento
        bool contain(const object &x)
        {
            for(int i = 1; i <= Conteo ; i++)  
            {
                if (array[i] == x)
                {
                    return true;
                }
                
            }

            return false;
        }


        // Delete min copia el primer elemento y lo saca del vector y lo devuelve
        // mezcla entre find min y delete min
        object deleteMin()
        {
            if( isEmpty( ) )
            {
                throw runtime_error("No hay mas elementos");
            }

            object minitem = array[1];

            array[1] = std::move(array[Conteo--]);
            PercolateDown( 1 );

            return (minitem);
        }

        // verificar si esta vacio el arreglo
        bool isEmpty() const 
        {
            if (Conteo == 0)
            {return true;}
            
            else 
            {return false;}
        }
        
        void deleteElement(const object &x) 
        {
            for (int i = 1; i <= Conteo; ++i) 
            {
                if (array[i] == x) {
                    array[i] = std::move(array[Conteo--]);
                    PercolateDown(i);
                    return;
                }
            }
            cout << "Tarea no encontrada." << endl;
        }

        void printQueueOrdenado() 
        {
            PriorityQueue<object> copia = *this;

            while (!copia.isEmpty()) 
            {
                cout << copia.deleteMin() << endl;
            }
        }

        auto extractQueueOrdenado() 
        {
            PriorityQueue<object> copia = *this;
            vector<Tarea> ordered;
            while (!copia.isEmpty()) 
            {
                ordered.push_back(copia.deleteMin());
            }

            return ordered;
        }
        
        void mostrarMenu() {
            cout << "\n========= MENU DE TAREAS =========" << endl;
            cout << "1. Agregar tarea" << endl;
            cout << "2. Mostrar tareas por clase" << endl;
            cout << "3. Verificar si existe una tarea" << endl;
            cout << "4. Marcar tarea como completada" << endl;
            cout << "5. Editar tarea" << endl;
            cout << "6. Salir" << endl;
            cout << "Seleccione una opcion: ";
        }

        void editarTarea(map<string, set<Tarea>>& tareasporclases, const string& nombreTarea, const string &nombreClase)
        {
            if (tareasporclases.find(nombreClase) == tareasporclases.end())
            {
                cout << "No existe la clase" << endl;
                return;
            }

            set<Tarea>& tarea = tareasporclases[nombreClase];
            
            Tarea buscada;
            buscada.task = nombreTarea;
            buscada.clase = nombreClase;

            auto it = tarea.find(buscada);

            if (it == tarea.end()) 
            {
                cout << "No existe la tarea '" << nombreTarea << "' en la clase '" << nombreClase << "'.\n";
                return;
            }

            Tarea copia = *it;

            tarea.erase(it);
            deleteElement(copia);

            // Editar campos
            cout << "Editando la tarea: " << nombreTarea << endl;
            
            cout << "Nueva dificultad: ";
            cin >> copia.dificultad;
            cin.ignore();

            cout << "Nueva fecha (días restantes): ";
            cin >> copia.fecha;
            cin.ignore();

            cout << "Nueva nota (A, B, C...): ";
            cin >> copia.nota;
            cin.ignore();

            cout << "¿Completada? (1 = Sí, 0 = No): ";
            cin >> copia.tareaCompletada;
            cin.ignore();

            // Actualizar prioridad (si depende de dificultad y fecha)
            copia.prioridad = copia.fecha * 100 + copia.dificultad;

            // Insertar la tarea editada de nuevo
            tarea.insert(copia);
            insert(copia);

            cout << "Tarea actualizada correctamente.\n";
        }


    private :

        int SizeDelArreglo;
        int Conteo;
        vector<object> array;
        map<string,set<string>> cursos;

        void PercolateDown(int hole) 
        {
            object tmp = std::move(array[hole]);
            int child;

            for(; hole * 2 <= Conteo; hole = child) 
            {
                child = hole * 2; 

                if (child != Conteo && array[child + 1] < array[child])
                {  
                    ++child;
                }
            
                if (array[child] < tmp)
                {
                    array[hole] = std::move(array[child]);
                }

                else
                {
                    break;
                } 
            } 

            array[hole] = std::move(tmp);
        }

};

void clear()
{
    cout << "\033[2J\033[1;1H"<< endl;
}


int main()
{
    int opcion;
    char find;
    int cant_Tareas;
    Tarea buscar;

    PriorityQueue<Tarea> pq;
    map<string, set<Tarea>> clases;

    do {
        pq.mostrarMenu();
        cin >> opcion;
        cin.ignore();

        string nombreTareaEditar;
        string nombreClaseEditar;

        switch(opcion) {
            case 1:
                pq.insertar(clases);
                break;
            case 2:
                pq.printQueueOrdenado();
                break;
            case 3:
                cout << "Ingresa el nombre de la tarea que quieres buscar: ";
                getline(cin, buscar.task);

                cout << "Ingresa el nombre de la clase de la tarea: ";
                getline(cin, buscar.clase);

                if (pq.contain(buscar)) {
                    cout << "La tarea esta en la lista." << endl;
                    }
                else {
                    cout << "La tarea NO esta en la lista." << endl;
                    }
                break;

            case 4:
                    
                break;
            case 5:

                cout << "Nombre de la tarea quiere editar?";
                getline(cin, nombreTareaEditar);

                cout << "Nombre de la clase: ";
                getline(cin, nombreClaseEditar);

                pq.editarTarea(clases, nombreTareaEditar, nombreClaseEditar);

                break;
            case 6:
                cout << "Gracias por usar el sistema de tareas. ¡Hasta luego!" << endl;
                break;
    
        
        
        
        // cout << "¿La tarea está completada? (1 = Sí, 0 = No): ";
        // cin >> valornuevo.tareaCompletada;
        // cin.ignore();

        // cout << "Nota estimada (A, B, C...): ";
        // cin >> valornuevo.nota;
        // cin.ignore();
        }

        
    } while (opcion != 6);
    
    return 0;
}
