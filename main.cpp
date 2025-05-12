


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
    int nota;
    int nota_Completa;
    int fecha;
    bool tareaCompletada;
    int prioridad;
    string clase;
    string comentarios;

    
    
    Tarea(string _tarea = "", int _dificultad = 0, int _nota = 0, int _fecha = 0, bool tarea_Completada = false, int _prioridad = 0, string _clase = "", string comentarios = "", int nota_Completa = 0)
    : task(_tarea), dificultad(_dificultad), nota(_nota), fecha(_fecha), tareaCompletada(tarea_Completada), prioridad(_prioridad), clase(_clase), comentarios(comentarios), nota_Completa(nota_Completa){}

    Tarea(const Tarea& other) : task(other.task), prioridad(other.prioridad), nota(other.nota), fecha(other.fecha), tareaCompletada(other.tareaCompletada), dificultad(other.dificultad), clase(other.clase), comentarios(other.comentarios), nota_Completa(other.nota_Completa) {}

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
            comentarios = other.comentarios;
            nota_Completa = other.nota_Completa;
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
        out << "Clase: " << t.clase << "\nTarea: " << t.task << "\nNota: " << t.nota  << "\nCompletada: " << (t.tareaCompletada ? "Sí" : "No") << "\n" << t.comentarios << "\n";
        return out;
    }

    bool operator<(const Tarea& other) const 
    {
        if (clase != other.clase) 
        {
            return clase < other.clase;
        }

        return task < other.task;
    }

    bool operator>(const Tarea& other) const 
    {
        if (clase != other.clase) 
        {
            return clase > other.clase;
        }

        return task > other.task;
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
            string nombreclase;
            
            cout << "¿Cuantas tareas desea agregar?: ";
            int cantidad;
            cin >> cantidad;
            cin.ignore();


            for (int i = 0; i < cantidad; ++i) 
            {

                cout << "\n--- Tarea #" << (i + 1) << " ---\n";

                cout << "\nInserte detalles de la tarea porfavor:\n " << endl;

                cout << "¿Para que clase es esta tarea?: ";
                getline(cin, nombreclase);
                valornuevo.clase = nombreclase;
                cout << "Diga el nombre de la tarea: ";
                getline(cin, valornuevo.task);

                cout << "Diga la dificultad de la Tarea: (1 - 10) ";
                cin >> valornuevo.dificultad;
                cin.ignore();

                cout << "Diga cuantos dias faltan para la entrega de la tarea: ";
                cin >> valornuevo.fecha;
                cin.ignore();

                cout << "Entra cuantos puntos cuesta la tarea? : pts ";
                cin >> valornuevo.nota_Completa;
                cin.ignore();

                int decisioncomentarios;
                cout << "Quieres entrar comentarios? (1.Si / 0.No): ";
                cin >> decisioncomentarios;
                cin.ignore();

        
                if(decisioncomentarios == 1)
                {
                    cout << "Entra los cometarios: ";
                    string comentariosnuevos;
                    getline(cin,comentariosnuevos);
                    valornuevo.comentarios = comentariosnuevos;
                }
                else
                {
                    valornuevo.comentarios = "";
                }

                valornuevo.prioridad = (valornuevo.fecha * 100) + valornuevo.dificultad;

                insert(valornuevo);

                clases[valornuevo.clase].insert(valornuevo);
                
                cout << "\nDale a enter para continuar: ";
                cin.ignore();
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

            for(; x.prioridad < array[hole / 2].prioridad; hole /= 2) 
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
                if (array[i] == x) 
                {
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
            cout << "1. Agregar tarea: " << endl;
            cout << "2. Mostrar tareas por prioridad: " << endl;
            cout << "3. Verificar si existe una tarea: " << endl;
            cout << "4. Mostrar average de por clase: (asigna automaticamente 0 a la assignacion que no se diga nota)" << endl;
            cout << "5. Editar tarea: (aqui se asigna si esta completada y nota)" << endl;
            cout << "6. Mostrar tareas hechas: " << endl;
            cout << "7. Salir: " << endl;
            cout << "Seleccione una opcion: ";
        }

        void editarTarea(map<string, set<Tarea>>& tareasporclases, const string& nombreTarea, const string &nombreClase)
        {
            auto itr = tareasporclases.find(nombreClase);
            if (itr == tareasporclases.end())
            {
                cout << "No existe la clase" << endl;
                return;
            }

            set<Tarea>& clase = itr -> second;
            
            
            Tarea buscada;
            buscada.task = nombreTarea;
            buscada.clase = nombreClase;

    
            auto it = clase.find(buscada);

            if (it == clase.end()) 
            {
                cout << "No existe la tarea '" << nombreTarea << "' en la clase '" << nombreClase << "'.\n";
                
                return;
            }

            Tarea copia = *it;
            string comentarios_guardados = copia.comentarios;// guardar comentarios
            int copia_De_Valor_Nota = copia.nota_Completa;

            clase.erase(it); // borra en el map
            deleteElement(copia); // borra en el priorityqueue

            // Editar campos
            cout << "Editando la tarea: " << nombreTarea << endl;
            
            //Dificultad
            cout << "Nueva dificultad: ";
            cin >> copia.dificultad;
            cin.ignore();

            //Fecha
            cout << "Nueva fecha (días restantes): ";
            cin >> copia.fecha;
            cin.ignore();

            //Nota
            cout << "La tarea cuesta la misma puntuacion? (1 = Sí, 0 = No)";
            int misma;
            cin >> misma;
            cin.ignore();
            if (misma)
            {
                copia.nota_Completa = copia_De_Valor_Nota;
            }
            else 
            {
                cout << "Entre nueva puntuacion (pts): ";
                cin >> copia.nota_Completa;
                cin.ignore();
            }


            //Tarea completada
            cout << "¿Completada? (1 = Sí, 0 = No): ";
            cin >> copia.tareaCompletada;
            cin.ignore();


            //Comentarios
            cout << "\nQuieres: \n1) Añadirle comentarios a los previos \n2) Dejar los comentarios como estan \n3) Añadir comentarios completamente nuevos \n4) No tener comentarios \n Cual desea? : ";
            int decisioncomentarios;
            cin >> decisioncomentarios;
            cin.ignore();

            while (decisioncomentarios > 4 || decisioncomentarios < 1 )
            {
                cout << "Inserte un numero del menu: ";
                cin >> decisioncomentarios;
                cin.ignore();
            }
            
            string comentarios_nuevos;

            switch (decisioncomentarios)
            {
            case 1:
                cout << "inserta comentarios nuevos: ";
                getline(cin,comentarios_nuevos); 
                copia.comentarios = comentarios_guardados + comentarios_nuevos;
                break;
            
            case 2:
                copia.comentarios = comentarios_guardados;
                break;

            case 3:
                cout << "inserta comentarios nuevos: ";
                getline(cin,comentarios_nuevos); 
                copia.comentarios = comentarios_nuevos;
                break;

            case 4:
                copia.comentarios = "";
                break;
            }
            
            
            //Actualizar notas

            cout << "Quieres Agrerar la puntuacion de la tarea? (1.Si / 0.No): ";
            int agregarnota;
            cin >> agregarnota;
            cin.ignore();

            int valornotanuevo;
            if(agregarnota == 1)
            {
                cout << "\nQue nota sacaste?: ";
                cin >> valornotanuevo;
                cin.ignore();

                copia.nota = valornotanuevo;
                
            }
            
            // Actualizar prioridad (si depende de dificultad y fecha)
            copia.prioridad = copia.fecha * 100 + copia.dificultad;

            // Insertar la tarea editada de nuevo
            clase.insert(copia);
            insert(copia);

            cout << "Tarea actualizada correctamente.\n";
        }

        void calcularPromedioClase(const map<string, set<Tarea>>& clases, const string& nombre) 
        {
            auto it = clases.find(nombre);

            if (it == clases.end()) 
            {
                cout << "La clase " << nombre << " no existe." << endl;
                return;
            }
        
            const set<Tarea>& tareas = it->second;
            double suma = 0;
            int total = 0;
        
            for (const auto& tarea : tareas) 
            {
                suma += tarea.nota;
                total++;
            }
        
            double promedio = total > 0 ? suma / total : 0;
            cout << "Clase: " << nombre << ", Promedio: " << fixed << setprecision(2) << promedio << endl;
        }

        void imprimir_completadas(const map<string, set<Tarea>>& clases, const string& nombre)
        {
            auto it = clases.find(nombre);

            if (it == clases.end()) 
            {
                cout << "La clase " << nombre << " no existe." << endl;
                return;
            }
        
            const set<Tarea>& tareas = it->second;


            for (auto a: tareas)
            {
                if (a.tareaCompletada)
                {cout << a << endl;}
            }
        }

        void imprimir_completadas(const map<string, set<Tarea>>& clases)
        {
            for (const auto& par : clases)
            {
                const string& nombreClase = par.first;
                const set<Tarea>& tareas = par.second;

                for (const Tarea& tarea : tareas)
                {
                    if (tarea.tareaCompletada)
                    {
                        cout << tarea << endl;
                    }
                }
            }
        }


    private :

        int SizeDelArreglo;
        int Conteo;
        vector<object> array;

        void PercolateDown(int hole) 
        {
            object tmp = std::move(array[hole]);
            int child;

            for(; hole * 2 <= Conteo; hole = child) 
            {
                child = hole * 2; 

                if (child != Conteo && array[child + 1].prioridad < array[child].prioridad)
                {  
                    ++child;
                }
            
                if (array[child].prioridad < tmp.prioridad)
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
        clear();

        // while(opcion != 7)
        // {
        //     cout << "Entre un numero del 1 a 6: ";
        //     cin >> opcion;
        //     cin.ignore();
        // }

        string nombreTareaEditar;
        string nombreClaseEditar;
        string nombre_average_clase;

        switch(opcion) 
        {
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

                if (pq.contain(buscar)) 
                {
                    cout << "La tarea esta en la lista." << endl;
                }

                else 
                {
                    cout << "La tarea NO esta en la lista." << endl;
                }
                break;

            case 4:
                
                cout << "Entre el nombre de la clase: ";
                getline(cin, nombre_average_clase);

                pq.calcularPromedioClase(clases, nombre_average_clase);

                
                break;

            case 5:
                
                cout << "Nombre de la tarea quiere editar: ";
                getline(cin, nombreTareaEditar);

                cout << "Nombre de la clase: ";
                getline(cin, nombreClaseEditar);

                pq.editarTarea(clases, nombreTareaEditar, nombreClaseEditar);

                break;

            case 6:
                int tareashechas;
                cout << "Quieres ver todas las tareas hechas o las de una clase en especifico?: (0. Todas/ 1.una clase especifica) ";
                cin >> tareashechas;
                cin.ignore();

                if(tareashechas)
                {
                    string nombreDeClasesHechas;
                    cout << "Entra nombre de la clase: ";
                    getline(cin,nombreDeClasesHechas);
                    pq.imprimir_completadas(clases, nombreDeClasesHechas);
                }

                else
                {
                    pq.imprimir_completadas(clases);
                }
                break;

            case 7:
                
                cout << "Gracias por usar el sistema de tareas. ¡Hasta luego!" << endl;
                break;
        }
        
    } while (opcion != 7);
    
    return 0;
}
