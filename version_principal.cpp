#include <ctime>
#include <iostream>
#include <fstream>
using namespace std;

//  Grupo conformado por:
//  Juan Berrizbeitia Ci:33003278
//  Luis Grippo Ci: 32534822
//  Samantha Marquez Ci: 32514068
//  Algoritmos y Estructuras de Datos
//  Profesor: Yisheng Leon
//  Operacion Yggdrasil CRUD

// Todos los TDA

struct NodoEscudo {
  int identificador_escudo; // Estos identificadores son escenciales para el
                            // manejo de estos datos en sus actualizadores
  // Son los factores de unicidad
  string nombre_escudo;
  string tipo_escudo;
  int absorcion; // estadistica principal
  int durabilidad; // estadistica secundaria
  int peso; // estadistica terciaria
  NodoEscudo *siguiente_escudo;
};

struct PilaDefensa {
  NodoEscudo *tope;
};
// Cada escudo tipo FISICO tendra una absorcion de 30pts
// Cada escudo tipo ANTIPLASMA tendra una absorcion de 40pts
// Cada escudo de tipo ESPEJO tendra una absorcion de 50pts

// Mas adelante, en el struct, se van a fijar como solo se inicializa el
// operativo con la PilaDefensa, el NodoEscudo no forma parte del struct La idea
// es que PilaDefensa t=contiene al puntero TOPE que apunta al primer escudo de
// la pila. Es un struct que tiene a un puntero que apunta a otro struct Luis se
// va a encargar de inicializar estos escudos a cada operativo dependiendo de la
// clase elegida, y que la PilaDefensa del operativo apunte al primer escudo de
// la pila y que los demas escudos se apunten entre si

// JUGGERNAUT nace con 3 escdos FISICOS
// EJECUTOR nace con 1 escudo ANTIPLASMA3
// HAACKER nace sin escudos.

// Otra cosa importante es que cada escudo va a tener un identificador diferente
// (me enacnatria que se un int generado aleatoriamente) para poder manipularlos
// Todavia no se como podriamos inicializar ese identificador

//Consideraciones de flujo de batalla:
//El uso de habilidades se hace luego de la insercion

struct NodoMunicion {
  int identificador_municion; // ID
  string nombre_arma;
  string tipo_blast;
  int daño; // estadistica principal
  int municion; // estadistica secundaria
  int costo_uso; // estadistica terciaria
  NodoMunicion *sig_municion;
};

struct ColaArsenal {
  NodoMunicion *frente;
  NodoMunicion *final;
};

// Estructura del operativo
// Aqui se registrara todo acerca de los personajes.
// Sus datos principales y lo mas importante, su id.
struct Operativo {
  // Caracteristicas principales
  int id_numerico;
  string nombre_clase; // nombre del personaje
  int bando_perteneciente;
  int clase_tipo;

  //Caracteristica secundaria
  int fortaleza; // Identificador fortaleza de enemigo o aliado
  int daño; //  Dano provocado de enemigo o aliado
  int salud; // ptos de vida en base a la entidad
  int rapidez; // Orden de turnos
  int hp_base;
  int ataque; // XOR colapsado de fortaleza/danio: el stat de combate real (Dano = ataque - defensa)
  bool es_heroe; // true si se estampo desde heroes.txt (desbloquea el Control Mental)
  bool recien_convertido;

  PilaDefensa *escudos_tope;
  ColaArsenal *municiones_tope;

  // Aclaracion importante: El ID del personaje sera el uncio dato INMUTABLE en
  // el sistema MEdiante este dato se organiza la insercion, el guardado, se
  // balanceara el arbol en futura entrega Es el parametro mas escencial del
  // sistema de datos. Por eso hemos decidido que sera lo unico inmutable

  Operativo(int id, string personaje, int bando, int hp, int clase, int fort, int lesion, int turno, bool heroe = false) {
    // Datos principales
    id_numerico = id;
    nombre_clase = personaje;
    bando_perteneciente = bando;
    hp_base = hp;
    clase_tipo = clase;
    // Datos secundarios
    fortaleza = fort;
    daño = lesion;
    rapidez = turno;
    salud = hp;
    ataque = (fort > 0) ? fort : lesion; // colapso XOR: fortaleza y danio son el mismo stat de combate
    es_heroe = heroe;
    recien_convertido = false;
    // Se crean en el Heap
    escudos_tope = new PilaDefensa();
    escudos_tope->tope = NULL;

    municiones_tope = new ColaArsenal();
    municiones_tope->frente = NULL;
    municiones_tope->final = NULL;
  } // Esto es un constructor. Le asigna directamente al personaje las variables
    // que recibe, para no estar peleando luego con agregarlos manualmente

  ~Operativo() {
    while (escudos_tope->tope != NULL) {
      NodoEscudo *temporal1 = escudos_tope->tope;
      escudos_tope->tope = temporal1->siguiente_escudo;
      delete temporal1;
      temporal1 = NULL;
    }
    while (municiones_tope->frente != NULL) {
      NodoMunicion *temporal1 = municiones_tope->frente;
      municiones_tope->frente = temporal1->sig_municion;
      delete temporal1;
      temporal1 = NULL;
    }
    municiones_tope->final = NULL;
    delete escudos_tope;
    delete municiones_tope;
  } // Este es el DESTRUCTOR
};

struct NodoBTree {
  Operativo* ocupantes[3+1];
  NodoBTree* descendientes[4+1]; //Ambos arrays tienen un ocupante EXTRA para manejar el rebose y el split
  int contador;
};

struct Vocero_Recursion {
  bool hubo_split = false;
  Operativo *mediana_a_subir = NULL;
  NodoBTree *hijo_derecho = NULL;
};

// asignaciones universales, todo con enteros pa que sea mas facil y rapido
// trabajar con strings es un dolor, mejor comparar enteritos
// bandos: NEON=1, OMEGA=2
// clases: JUGGERNAUT=1, EJECUTOR=2, HACKER=3
// escudos: FISICO=1, ANTIPLASMA=2, ESPEJO=3

// Lista enlazada principal
// Aqui se guardaran todos los personajes
// El metodo de ordenacion es creciente. De menor a mayor.

//

// Operativo *lista_personajes1 = NULL; 

//

NodoBTree *Arbol = NULL;

struct PersonajePlantilla {
  int id;
  string nombre;
  int fortaleza; // XOR con danio: uno trae valor, el otro 0 (el "-" del archivo)
  int danio;
  int salud;
  int rapidez;
};

//Ojo: como tanto personaje, especie y heroe contemplan las mismas stats, se hace una sola plantilla para los tres.
//En el operativo habria que agregar un booleano de "es_heroe" para distinguirlo de los heroes

struct ArmaCatalogo {
  int id;
  string nombre;
  string tipo;
  int danio;
  int muni;
  int costo;
};

struct EscudoCatalogo {
  int id;
  string nombre;
  string tipo;
  int absorcion;
  int durabilidad;
  int peso;
};

PersonajePlantilla *catalogoEspecies = NULL;
int totalEspecies = 0;
PersonajePlantilla *catalogoPersonajes = NULL;
int totalPersonajes = 0;
PersonajePlantilla *catalogoHeroes = NULL;
int totalHeroes = 0;
ArmaCatalogo *listaArmasGlobal = NULL;
int totalArmas = 0;
EscudoCatalogo *catalogoEscudos = NULL;
int cantEscudos = 0;

//tope de cordura para las cabeceras de los .txt: un N absurdo (negativo o gigante, sea por corrupcion
//o edicion a mano) se rechaza ANTES del new[]. Asi ni revienta el new[] con tamano negativo ni se
//intenta reservar memoria masiva
const int MAX_CATALOGO = 10000;

//tope de cordura para los stats que se editan a mano: mas alla de esto la suma ataque+daño del combate desborda el int
const int tope_razonable = 100000;

void equipar_operativo_desde_catalogo(Operativo *op, int indice);
void equipar_arma_desde_catalogo(Operativo *op, int indice);
void equipar_escudo_desde_catalogo(Operativo *op, int indice);

//true si la linea es un entero puro: permite signo y espacios en los bordes, nada mas
bool es_entero_valido(const string &linea) {
  //trabajo con dos marcas, inicio y fin, que delimitan el contenido real de la linea
  size_t inicio = 0, fin = linea.size();
  //me como los espacios/tabs de los bordes (izquierda con inicio, derecha con fin)
  while (inicio < fin && (linea[inicio] == ' ' || linea[inicio] == '\t' || linea[inicio] == '\r')) inicio++;
  while (fin > inicio && (linea[fin - 1] == ' ' || linea[fin - 1] == '\t' || linea[fin - 1] == '\r')) fin--;
  //si despues de recortar no quedo nada, no hay numero
  if (inicio >= fin) return false;
  //dejo pasar un unico signo al frente (+ o -) y adelanto la marca de inicio
  if (linea[inicio] == '+' || linea[inicio] == '-') inicio++;
  if (inicio >= fin) return false; //venia solo el signo, sin digitos
  //de aca al final TODO tiene que ser digito, si aparece otra cosa se cae el input y rechazo inmediatamente
  for (size_t verificador = inicio; verificador < fin; verificador++)
    if (linea[verificador] < '0' || linea[verificador] > '9') return false; //esto chequea por codigo ascii (todos los numeros caen entre '0' y '9', si se sale de ese rango, es algo mas)
  return true; //paso todos los guards: es un input totalmente valido
}

//blindaje de enteros: lee la linea completa y solo la acepta si es un entero puro. si el input trae
//basura (ej "1jndns ajnfidf") se descarta ENTERO y se vuelve a preguntar; nunca se queda con un
//numero arrancado a la fuerza del texto invalido
void blindaje_entrada(int &entrada) {
  string linea;
  while (true) {
    //leo la linea entera de una. si cerraron la entrada corto el programa limpio
    if (!getline(cin, linea)) { cout << endl << "[SISTEMA] Entrada cerrada. Saliendo." << endl; exit(0); }
    //solo si la linea es un entero de verdad la paso a numero con stoi
    if (es_entero_valido(linea)) {
      try { entrada = stoi(linea); return; }
      catch (...) { /* era un entero valido pero no cabe en un int, vuelvo a preguntar */ }
    }
    //cualquier basura cae aca y se repregunta, nunca me quedo con un numero arrancado a medias, siempre con algo valido
    cout << "[!] INTERFERENCIA DETECTADA: ingrese unicamente un valor numerico >> ";
  }
}


NodoMunicion *procedimiento_busqueda_municion(Operativo *operativo_recibido, int municion_modificar);

NodoEscudo *procedimiento_busqueda_escudo(Operativo *operativo_recibido, int escudo_modificar);

bool el_id_en_equipo_serepite(int id, Operativo *op, string escudo_o_arma) { //por faavor escribir en el parametro de escudo o arma: "escudo" "arma" en minuscula
  if (escudo_o_arma == "escudo") {
    NodoEscudo *resultado = procedimiento_busqueda_escudo(op, id);
    if (resultado) return true;
    else return false;
  }
  else {
    NodoMunicion *resultado = procedimiento_busqueda_municion(op, id);
    if (resultado) return true;
    else return false;
  }
}

//limpieza de pantalla para una experiencia mas placentera para el usuario. se puede togglear (opcion del menu)
//usa secuencias de escape ANSI (linux/macos y terminales modernas): \033[2J borra la pantalla,
//\033[3J borra el scrollback y \033[H manda el cursor arriba
bool g_limpiar_pantalla = true;

void limpiar_terminal() {
  if (g_limpiar_pantalla) cout << "\033[2J\033[3J\033[H" << flush;
}

//pausa "presione enter para continuar" para que el jugador alcance a leer antes de limpiar
//solo pausa si la limpieza esta activa (si no, el flujo corre de corrido como antes)
void pausar() {
  if (!g_limpiar_pantalla) return;
  cout << endl << ">> Presione ENTER para continuar...";
  string descarte;
  getline(cin, descarte); //toda la entrada es por lineas, asi que un getline consume el enter
}

//blindaje de texto: lee una linea completa (nombres con espacios) y repregunta si queda vacia
void blindaje_texto(string &texto) {
  //leo la linea de una. si cerraron la entrada salgo limpio, igual que en el blindaje de enteros
  if (!getline(cin, texto)) { cout << endl << "[SISTEMA] Entrada cerrada. Saliendo." << endl; exit(0); }
  if (!texto.empty() && texto.back() == '\r') texto.pop_back(); //si vino de windows le saco el \r del final (eso hace popback, popea lo del final)
  //un nombre vacio no me sirve, asi que insisto hasta que escriban algo
  while (texto.empty()) {
    cout << "[!] El texto no puede quedar vacio, intente de nuevo >> ";
    if (!getline(cin, texto)) { cout << endl << "[SISTEMA] Entrada cerrada. Saliendo." << endl; exit(0); }
    if (!texto.empty() && texto.back() == '\r') texto.pop_back();
  }
}

int dado_insercion() { //dado insercion que devuelve de una a tres inserciones
  int cantidad_insercion;
  return cantidad_insercion = (rand() % 3) + 1;
}

int coin_flip() { //tirada de moneda para ver quien lanza primero el dado
  int lado_ganador;
  return lado_ganador = (rand() % 2) + 1;
}

bool pila_escudos_esta_vacia(Operativo *op) { // Verificacion basica
  if (op->escudos_tope->tope == NULL) {
    return true;
  } else {
    return false;
  }
}

bool cola_municiones_esta_vacia(Operativo *op) {
  // lo que importa es si el frente de la cola del operativo tiene algo
  if (op->municiones_tope->frente == NULL) {
    return true;
  } else {
    return false;
  }
}

void pop_pila_escudos(Operativo *operativo_recibido) { // Primitiva
  // No hace falta chequeo de si esta vacia o no ya que estara dentro de
  // funciones ya previamente chequeadas
  // Esta, a diferencia del otro pop, saca el nodo y lo elimina automaticamente.
  // Escencial para los algoritmos posteriores de yuso de escudos
  // Tambien para el eliminado del sistema

  NodoEscudo *temporal1 = operativo_recibido->escudos_tope->tope;
  operativo_recibido->escudos_tope->tope = temporal1->siguiente_escudo;
  delete temporal1;
  temporal1 = NULL;
}

void push_pila_escudos(Operativo *operativo_recibido, // Primitiva
                       NodoEscudo *nuevo_escudo) {
  // Insercion simple en pila de escudos

  if (operativo_recibido->escudos_tope->tope == NULL) {
    operativo_recibido->escudos_tope->tope = nuevo_escudo;
    nuevo_escudo->siguiente_escudo = NULL;
  } else {
    nuevo_escudo->siguiente_escudo = operativo_recibido->escudos_tope->tope;
    operativo_recibido->escudos_tope->tope = nuevo_escudo;
  }
}

void pop_cola_municiones(Operativo *operativo_recibido) { // Primitiva
  // A diferencia de los otros pops, este saca el nodo y lo elimina. Este
  // algoritmo es escencial para la eliminacion de la cola Y posteriormente para
  // acciones como disparos

  NodoMunicion *temporal1 = operativo_recibido->municiones_tope->frente;
  operativo_recibido->municiones_tope->frente = temporal1->sig_municion;
  delete temporal1;
  temporal1 = NULL;

  if (operativo_recibido->municiones_tope->frente == NULL) {
    operativo_recibido->municiones_tope->final = NULL;
  }
}

void push_cola_municiones(Operativo *operativo_recibido, // Primitiva
                          NodoMunicion *nuevo_municion) {
  // Insercion simple de un nodo por frente de la cola

  if (operativo_recibido->municiones_tope->frente == NULL) {
    operativo_recibido->municiones_tope->frente = nuevo_municion;
    operativo_recibido->municiones_tope->final = nuevo_municion;
  } else {
    operativo_recibido->municiones_tope->final->sig_municion = nuevo_municion;
    operativo_recibido->municiones_tope->final = nuevo_municion;
  }
}

NodoBTree *nueva_estacion() { //Creacion de una nueva estacion o "nodo" del arbol. se settean todos sus campos a NULL

  NodoBTree *estacion_nueva = new NodoBTree();

  for (int i = 0; i < 4; i++) {
    estacion_nueva->ocupantes[i] = NULL;
  }

  for (int i = 0; i < 5; i++) {
    estacion_nueva->descendientes[i] = NULL;
  }

  estacion_nueva->contador = 0;
  return estacion_nueva;

}

bool arbol_esta_vacio() {
  return (Arbol == NULL);
}

bool estacion_es_hoja(NodoBTree *nodo) { //Por logica de arbol, si el nodo no tiene el primer descendiente, no tiene ninguno (matematica del arbol)
  if (nodo == NULL) {
    return true;
  }
  if (nodo->descendientes[0] == NULL) {
    return true;
  }
  else {
    return false;
  }
}

int posicion_relativa(NodoBTree *estacion, int id_buscar) { //primitiva que ayuda a intuir por donde bajar para buscar un id en especifico
  int i = 0;
  while (i < estacion->contador && estacion->ocupantes[i]->id_numerico < id_buscar) {
    i++;
  }
  return i; //Retorna exactamente el I del hijo por donde bajar
}

int buscar_posicion(NodoBTree *estacion, int id_buscar) { //busca la posicion en la que esta una clave del nodo
  int i = 0;
  while (i < estacion->contador && estacion->ocupantes[i]->id_numerico != id_buscar) {
    i++;
  }
  if (i >= estacion->contador) {
    return -1; //si no encontro, retorna -1 (codigo de error)
  }
  else {
    return i;
  }
}

bool esta_en_conflicto(NodoBTree *estacion) {
  if (estacion == NULL || estacion->contador <= 0) return false;
  int primer_bando = 0;
  for (int i = 0; i < estacion->contador; i++) {
    if (estacion->ocupantes[i]->hp_base > 0) { //guard importante: no me interesan los muertos
      primer_bando = estacion->ocupantes[i]->bando_perteneciente; 
      break;
    }
  }
  for (int i = 0; i < estacion->contador; i++) {
    if (estacion->ocupantes[i]->hp_base > 0 && estacion->ocupantes[i]->bando_perteneciente != primer_bando) { //Solo devuelve ocupantes VIVOS.
      //Hay bandos opuestos en nodo, hay conflicto
      return true;
    }
  }
  return false;
}

Operativo *buscar_en_arbol(NodoBTree *nodo_actual, int id_buscar) { //funcion recursiva que busca en el arbol un operativo en especifico y devuelve una referencia a el

  if (nodo_actual == NULL) {
    return NULL;
  }
  
  int i = posicion_relativa(nodo_actual, id_buscar);

  if (i < nodo_actual->contador && nodo_actual->ocupantes[i]->id_numerico == id_buscar) {
    return nodo_actual->ocupantes[i];
  }

  if (estacion_es_hoja(nodo_actual)) {
    return NULL;
  }

  return buscar_en_arbol(nodo_actual->descendientes[i], id_buscar);

}

Operativo *busqueda_de_operativo(int id_buscar) {
  return buscar_en_arbol(Arbol, id_buscar);
}

void insertar_en_estacion(NodoBTree *estacion, Operativo *insercion, NodoBTree *hijo_derecho) { //Maneja ambos casos de una vez (La reinsercion en desenpilado reasignando hijo derecho y la insercion comun)
  //esto para que, se llame o no durante el split, la funcion solucione esos ambos casos (en el caso de que no sea un split donde se reasignen hijos, el parametro va nuleado)
  int i = estacion->contador - 1;
  while (i >= 0 && insercion->id_numerico < estacion->ocupantes[i]->id_numerico) {
    estacion->ocupantes[i+1] = estacion->ocupantes[i];
    estacion->descendientes[i+2] = estacion->descendientes[i+1];
    i--;
  }
  estacion->ocupantes[i+1] = insercion;
  estacion->descendientes[i+2] = hijo_derecho;
  estacion->contador++;
}

Vocero_Recursion split(NodoBTree *estacion) { //funcion que maneja el split: empaqueta toda la informacion a llevar al padre directamente en un dato de struct vocero_recursion
  Vocero_Recursion devuelta;
  devuelta.hubo_split = true;

  NodoBTree *estacion_nueva = nueva_estacion();
  devuelta.mediana_a_subir = estacion->ocupantes[2]; //nuestra convencion de mediana en btree orden 4 es la clave [2]
  estacion_nueva->ocupantes[0] = estacion->ocupantes[3]; //Posicion de rebose
  estacion_nueva->descendientes[0] = estacion->descendientes[3];
  estacion_nueva->descendientes[1] = estacion->descendientes[4];
  estacion->descendientes[3] = NULL;
  estacion->descendientes[4] = NULL;
  estacion->ocupantes[3] = NULL;
  estacion->contador = 2;
  estacion_nueva->contador++;
  devuelta.hijo_derecho = estacion_nueva;

  return devuelta;
}

Vocero_Recursion insercion_recursiva (NodoBTree *estacion, Operativo *insertar) { //insercion general. esta funcion inserta, verifica si hay overflow, split, soluciona el split, todo
  Vocero_Recursion resultado;
  if (estacion_es_hoja(estacion)) {
    insertar_en_estacion(estacion, insertar, NULL);
  }
  else {
    int i = posicion_relativa(estacion, insertar->id_numerico);
    Vocero_Recursion abajo = insercion_recursiva(estacion->descendientes[i], insertar);

    if (abajo.hubo_split) {
      insertar_en_estacion(estacion, abajo.mediana_a_subir, abajo.hijo_derecho);
    }

  }
  if (estacion->contador > 3) { //Unico verificador de SPLIT. >3 arbitrario ya que es el maximo de operativos permitidos en estacion
    resultado = split(estacion);
  }
  return resultado;
}

void ordenacion_en_arbol(Operativo *insertar) {
  // si el arbol esta vacio creamos la primera estacion (nodo raiz)
  if (arbol_esta_vacio()) {
    NodoBTree *estacion_nueva = nueva_estacion();
    Arbol = estacion_nueva;
    insertar_en_estacion(estacion_nueva, insertar, NULL);
    return;
  }

  // si el id ya existe, lo borramos y no insertamos (el dado pierde la bala)
  if (busqueda_de_operativo(insertar->id_numerico)) {
    delete insertar;
    insertar = NULL;
    return;
  }

  // insercion recursiva que puede devolver que hubo split
  Vocero_Recursion splitear_raiz = insercion_recursiva(Arbol, insertar);

  // si la raiz se partio, creamos una nueva raiz con la mediana
  // esto hace que el arbol crezca en altura
  if (splitear_raiz.hubo_split) {
    NodoBTree *nueva_raiz = nueva_estacion();
    nueva_raiz->ocupantes[0] = splitear_raiz.mediana_a_subir;
    nueva_raiz->descendientes[0] = Arbol;
    nueva_raiz->descendientes[1] = splitear_raiz.hijo_derecho;
    nueva_raiz->contador++;
    Arbol = nueva_raiz;
  }

}

bool hubo_underflow(NodoBTree *estacion) { //el underflow en orden 4 es 0 claves
  return (estacion->contador < 1);
}

NodoBTree *buscar_estacion(NodoBTree *estacion, Operativo *referencia) { //A que estacion pertenece x operativo??
  if (arbol_esta_vacio()) {
    return NULL;
  }
  if (estacion_es_hoja(estacion)) { //Llegue a hoja y no he conseguido aun. Hago ultima busqueda en hoja
    int i = 0;
    while (i < estacion->contador && estacion->ocupantes[i]->id_numerico != referencia->id_numerico) {
      i++;
    }
    if (i >= estacion->contador) {
      return NULL;
    }
    else {
      return estacion;
    }
  }

  //Verifico en estacion actual
  int i = buscar_posicion(estacion, referencia->id_numerico);
  if (i == -1) {
    int k = posicion_relativa(estacion, referencia->id_numerico);
    return buscar_estacion(estacion->descendientes[k], referencia);
  }
  else {
    return estacion;
  }
}

NodoBTree *buscar_hoja_mayores(NodoBTree *estacion) {//Busqueda de hoja en base a una sola bajada direccional 
  if (estacion_es_hoja(estacion)) {
    return estacion;
  }
  else {
    int k = estacion->contador;
    return buscar_hoja_mayores(estacion->descendientes[k]);
  }
}

Operativo *busqueda_predecesor(Operativo *a_borrar) {
  NodoBTree *estacion_perteneciente = buscar_estacion(Arbol, a_borrar);
  if (estacion_perteneciente == NULL) { //Si no se encontro, simplemente no hay por donde buscar
    //Creo que es innecesario poner un cout de aviso ya que esta es un helper
    return NULL;
  }
  if (estacion_es_hoja(estacion_perteneciente)) { //Si la estacion es hoja, no hay predecesor el cual buscar. Simplemente se
    // elimina en la estacion
    return NULL;
  }
  //En que posicion esta mi operativo??
  int i = buscar_posicion(estacion_perteneciente, a_borrar->id_numerico);
  if (i == -1) {
    return NULL;
  }
  //Busqueda de la hoja
  estacion_perteneciente = estacion_perteneciente->descendientes[i];
  NodoBTree *estacion_hoja = buscar_hoja_mayores(estacion_perteneciente);

  return estacion_hoja->ocupantes[estacion_hoja->contador - 1];
}

void borrado_en_hoja(NodoBTree *estacion, int id_a_borrar, bool liberar, bool hoja) {
  //Verificacion de hoja (Creo que sera innecesario)
  if (hoja) {
    if (!estacion_es_hoja(estacion)) {
        return;
    }
  }
  int i = buscar_posicion(estacion, id_a_borrar);
  if (i == -1) return;
  //Es el operativo a borrar el ultimo elemento de la estacion?
  if (i + 1 >= estacion->contador) {
    //De ser asi, solo lo elimino
    if (liberar) {delete estacion->ocupantes[i];}
    estacion->contador--;
  }
  else {
    //muevo el/los siguientes
    if (liberar) {delete estacion->ocupantes[i];}
    estacion->contador--;
    for (int k = i; k < estacion->contador; k++) {
      estacion->ocupantes[k] = estacion->ocupantes[k+1];
    }
  }
}

void borrado_interno(Operativo *a_borrar) {
  //En que estacion esta?
  NodoBTree *estacion_perteneciente_operativo = buscar_estacion(Arbol, a_borrar);
  if (estacion_perteneciente_operativo == NULL) return;
  //Quien es su predecesor??
  Operativo *predecesor = busqueda_predecesor(a_borrar);
  if (predecesor == NULL) return;
  //Ojo al orden de lineas
  int i = buscar_posicion(estacion_perteneciente_operativo, a_borrar->id_numerico);
  if (i == -1) return;
  //Mi operativo a borrar esta en posicion i
  NodoBTree *estacion_perteneciente_predecesor = buscar_estacion(Arbol, predecesor);
  int k = buscar_posicion(estacion_perteneciente_predecesor, predecesor->id_numerico);
  if (k == -1) return;
  //Mi predecesor esta en posicion k
  delete a_borrar;
  estacion_perteneciente_operativo->ocupantes[i] = predecesor;
  borrado_en_hoja(estacion_perteneciente_predecesor, predecesor->id_numerico, false, false);
  // como el predecesor siempre es el ultimo de la hoja, no hay que andar corriendo datos en la hoja
  // aca va una explicacion importante del borrado interno:
  // lo que hacemos es pisar la posicion del que queremos borrar con su predecesor
  // borramos el que queriamos borrar, el predecesor se mueve a esa posicion
  // pero ojo: en el nodo de donde venia el predecesor NO lo borramos de verdad (porque acabamos de moverlo)
  // solo lo "obsoletizamos" restando al contador, para que el programa sepa que ya no esta ahi
  // el contador es la unica verdad. por eso le pasamos false al liberar, pa que no lo borre de memoria todavia
}

bool puede_prestar(NodoBTree *estacion) { //en orden 4, la prestabilidad se da por +1 ocupantes en nodo
  return (estacion->contador > 1);
}

void insertar_hijo_borrow(NodoBTree *padre, int indice_pobre, int derecha_o_izquierda) { //1 por DERECHA, 2 por IZQUIERDA
  if (derecha_o_izquierda == 1) {
    //Es borrow por derecha
    //Busco el mayor elemento de descendientes[indice_pobre]
    int i = padre->descendientes[indice_pobre]->contador; 
    NodoBTree *hijo_pasar = padre->descendientes[indice_pobre + 1]->descendientes[0];
    padre->descendientes[indice_pobre]->descendientes[i+1] = hijo_pasar; //i+1 para no pisar el hijo ya existiente (1 hijo)
    int k = 0;
    //Corro todos los hijos restantes que quedarom MAS ALLA del hijo trasladado
    while (k < padre->descendientes[indice_pobre+1]->contador+1) {
      padre->descendientes[indice_pobre+1]->descendientes[k] = padre->descendientes[indice_pobre+1]->descendientes[k+1];
      k++;
      //Este ciclo ya sobreescribe y desenlaza el array del nodo transferido
    }
  }
  else {
    //Es borrow por izquierda
    // el que presta es el hermano izquierdo (padre->descendientes[indice_pobre-1])
    // dona su ULTIMO hijo, que va al primer puesto del pobre
    // como dona el ultimo, no hay que reordenar mucho
    // pero si hay que desenlazar, ojo
    int i = padre->descendientes[indice_pobre - 1]->contador-1;
    NodoBTree *hijo_pasar = padre->descendientes[indice_pobre-1]->descendientes[i+1];
    // corremos los hijos del pobre un lugar pa hacerle espacio al nuevo
    int k = padre->descendientes[indice_pobre]->contador;
    while (k >= 0) {
      padre->descendientes[indice_pobre]->descendientes[k+1] = padre->descendientes[indice_pobre]->descendientes[k];
      k--;
    }
    padre->descendientes[indice_pobre]->descendientes[0] = hijo_pasar;
    padre->descendientes[indice_pobre-1]->descendientes[i+1] = NULL;
  }
}

void borrow_derecho(NodoBTree *padre, int indice_nodo_pobre, bool hoja) { //Mi hermano de la derecha puede prestar??
  //El nodo pobre es padre->descendientes[indice_nodo_pobre]
  if (indice_nodo_pobre >= padre->contador) {
    return;
  }
  if (padre->descendientes[indice_nodo_pobre + 1] == NULL) {
    return;
  }
  if (!puede_prestar(padre->descendientes[indice_nodo_pobre + 1])) {
    return;
  } 
  //No es null y si puede prestar
  //Baja el separador y toma su lugar el menor del nodo a prestar
  //El separador es naturalmente padre->ocupantes[indice_nodo_pobre]
  Operativo *a_subir = padre->descendientes[indice_nodo_pobre + 1]->ocupantes[0];
  if (hoja) { //Hoja?? Inseramos sin mover hijos
    padre->descendientes[indice_nodo_pobre]->ocupantes[0] = padre->ocupantes[indice_nodo_pobre];
  }
  else { //No hoja?? Toca mover hijos
    insertar_hijo_borrow(padre, indice_nodo_pobre, 1);
    padre->descendientes[indice_nodo_pobre]->ocupantes[0] = padre->ocupantes[indice_nodo_pobre];
  }
  padre->descendientes[indice_nodo_pobre]->contador++;
  padre->ocupantes[indice_nodo_pobre] = a_subir;
  //Ahora la limpieza del nodo donante (cerrar el hueco)
  //Como es borrow derecho, sale el primer ocupante del derecho, por ende, hay que cerrar hueco
  borrado_en_hoja(padre->descendientes[indice_nodo_pobre + 1], a_subir->id_numerico, false, false);
}

void borrow_izquierdo(NodoBTree *padre, int indice_nodo_pobre, bool hoja) {
  if (indice_nodo_pobre <= 0) {
    return;
  }
  if (padre->descendientes[indice_nodo_pobre - 1] == NULL) {
    return;
  }
  if (!puede_prestar(padre->descendientes[indice_nodo_pobre - 1])) {
    return;
  }
  //Puede prestar
  //El separador es padre->ocupantes[indice_nodo_pobre-1] 
  //Busco ultimo elemento de nodo donante
  int i = padre->descendientes[indice_nodo_pobre-1]->contador - 1;
  Operativo *a_subir = padre->descendientes[indice_nodo_pobre - 1]->ocupantes[i];
  if (hoja) { //Estamos en hoja?? Simplemente insertamos sin mover hijos
    padre->descendientes[indice_nodo_pobre]->ocupantes[0] = padre->ocupantes[indice_nodo_pobre-1];
  }
  else { //No hoja, debo reposicionar hijos
    insertar_hijo_borrow(padre, indice_nodo_pobre, 2);
    padre->descendientes[indice_nodo_pobre]->ocupantes[0] = padre->ocupantes[indice_nodo_pobre-1];
  }
  padre->descendientes[indice_nodo_pobre]->contador++;
  padre->ocupantes[indice_nodo_pobre-1] = a_subir;
  //Como estoy pasando el ultimo dato del nodo donante, no hace falta tapar hueco
  //Pero si nullearlo
  padre->descendientes[indice_nodo_pobre-1]->ocupantes[i] = NULL;
  padre->descendientes[indice_nodo_pobre-1]->contador--;
  //En ambos casos, el elemento donado cae en la posicion 0, ya que por definicion, al estar en underflow, no tiene
  //ningun elemento
}

void merge_estaciones(NodoBTree *padre, int indice_izquierda) {
  // en el merge siempre el izquierdo se traga al derecho si puede
  // si no hay derecho, el izquierdo se convierte en el hermano izquierdo y traga al pobre
  // el separador que estaba en el padre baja al nodo fusionado
  // esto puede dejar al padre en underflow tambien, y el problema puede subir hasta la raiz (y ahi el arbol baja un nivel)

  // primero chequeamos casos

  //caso A
  if (padre->descendientes[indice_izquierda + 1] != NULL) {
    NodoBTree *izquierda = padre->descendientes[indice_izquierda];
    NodoBTree *derecha = padre->descendientes[indice_izquierda+1];

    izquierda->ocupantes[izquierda->contador] = padre->ocupantes[indice_izquierda];//separador
    //Esta funcion tambien contempla el traslado de hijos
    izquierda->contador++;

    // ahora tragamos los ocupantes del derecho
    // no es "todos", porque en esta logica los nodos hermanos siempre tienen 1 ocupante menos que el padre (el pobre tiene 0)
    // aca solo pasa el unico ocupante que tenia el derecho en [0]

    izquierda->ocupantes[izquierda->contador] = derecha->ocupantes[0];
    izquierda->contador++;
    //Ahora, hay que trasladar los hijos del nodo derecho al izquierdo
    //los cuales son exactamente 2
    //pero ojo, izquierda al comenzar teniendo 0 ocupantes puede tener 1 hijo al tratarse de nodo interno
    //contemplamos ese caso
    for (int i = 0; i < 2; i++) {
      izquierda->descendientes[i+1] = derecha->descendientes[i];
      derecha->descendientes[i] = NULL;
    }
    //Hecho el traslado de ocupantes e hijos, se elimina el nodo derecho
    delete derecha;
    derecha = NULL;

    //Se corren todos los ocupantes del padre ya que el separador bajo
    borrado_en_hoja(padre, padre->ocupantes[indice_izquierda]->id_numerico, false, false);
    //Corro todos los punteros proximos al del hijo fallecido para asi obsoletizarlo
    for (int i = indice_izquierda+1; i < padre->contador+1; i++) { //contador + 1 ya que previamente en borrado se bajo el contador (creo)
      padre->descendientes[i] = padre->descendientes[i+1];
    }
    padre->descendientes[padre->contador+1] = NULL;
  }

  //Caso B
  else {
    NodoBTree *izquierda = padre->descendientes[indice_izquierda-1];
    NodoBTree *derecha = padre->descendientes[indice_izquierda];
    //Ahora, como el derecha es el pobre, no hace falta transferencia de ocupantes, solo del hijo
    izquierda->ocupantes[izquierda->contador] = padre->ocupantes[indice_izquierda-1];
    izquierda->contador++;
    //Traslado de hijos. Izquierda tiene 2 hijos. Se debe trasladar el unico que tiene derecha en la posicion 2
    izquierda->descendientes[2] = derecha->descendientes[0];
    //Eliminacion del nodo derecho
    delete derecha;
    derecha = NULL;
    //Se corren todos los ocupantes del padre
    borrado_en_hoja(padre, padre->ocupantes[indice_izquierda-1]->id_numerico, false, false);
    //Se obsoletiza el puntero del hijo fallecido (es el ultimo)
    padre->descendientes[padre->contador+1] = NULL; //+1 ya que en borrado se resto el contador
  }
}

bool resolver_underflow(NodoBTree *padre, int indice_pobre) { //resuelve el underflow en las 3 variantes (ambos borrow y el merge). es recursiva
  if (padre == NULL) {
    return false;
  }

  if (padre->descendientes[indice_pobre+1] != NULL && puede_prestar(padre->descendientes[indice_pobre+1])) {
    bool es_hoja = estacion_es_hoja(padre->descendientes[indice_pobre]);
    borrow_derecho(padre, indice_pobre, es_hoja);
    return (padre->contador < 1);
  }
  else if (indice_pobre>0 && padre->descendientes[indice_pobre-1] != NULL && puede_prestar(padre->descendientes[indice_pobre-1])) {
    bool es_hoja = estacion_es_hoja(padre->descendientes[indice_pobre]);
    borrow_izquierdo(padre, indice_pobre, es_hoja);
    return (padre->contador < 1);
  }
  else {
    merge_estaciones(padre, indice_pobre);
    return (padre->contador < 1);
  }
}

bool propagar_underflow_derecha(NodoBTree *estacion) {//Helper para el caso del borrado interno (necesito saber donde esta el predecesor que se borro
  //y evaluar underflow en esa hoja)
  if (estacion_es_hoja(estacion)) {
    return hubo_underflow(estacion);
  }
  int indice = estacion->contador; //Baja por el mas a la derecha
  bool hijo_underflow = propagar_underflow_derecha(estacion->descendientes[indice]);
  if (hijo_underflow) {
    resolver_underflow(estacion, indice); //en var indice ya que el predecesor seria el mas a la derecha
  }
  return hubo_underflow(estacion);
}

bool borrar_recursivo(NodoBTree *estacion, int id) {
  if (estacion_es_hoja(estacion)) {
    borrado_en_hoja(estacion, id, true, true);
    return hubo_underflow(estacion);
  }

  int i = buscar_posicion(estacion, id);
  if (i != -1) { //lo encontro en nodo actual (y el nodo actual no es hoja)
    borrado_interno(estacion->ocupantes[i]);
    bool hijo_underflow = propagar_underflow_derecha(estacion->descendientes[i]);
    if (hijo_underflow) {
      resolver_underflow(estacion, i);
    }
  }

  else {//No lo encontro en este nodo. Toca bajar
    int i = posicion_relativa(estacion, id);
    bool hijo_underflow = borrar_recursivo(estacion->descendientes[i], id);
    if (hijo_underflow) {
      resolver_underflow(estacion, i);
    }
  }

  return hubo_underflow(estacion); //Este es el ultimo chequeo. Si esto devuelve true, la raiz es underflow y se elimina un nivel

}

void eliminar_operativo(int id_eliminar) { //funcion principal de eliminar operativo. hace las reestructuraciones necesarias completas
  if (Arbol == NULL) {
    return;
  }

  Operativo *existe = buscar_en_arbol(Arbol, id_eliminar);
  if (existe == NULL) {
    return;
  }

  borrar_recursivo(Arbol, id_eliminar);

  //Caso reduccion de nivel
  if (Arbol->contador == 0 && Arbol->descendientes[0] != NULL) {
    NodoBTree *vieja_raiz = Arbol;
    Arbol = Arbol->descendientes[0];
    vieja_raiz->descendientes[0] = NULL;
    delete vieja_raiz;
  }

  else if (Arbol->contador == 0 && estacion_es_hoja(Arbol)) {
    delete Arbol;
    Arbol = NULL;
  }

}

void contar_muertos(NodoBTree *estacion, int &conteo_muertos) { //Primer helper para la limpieza post conflicto. Necesito primero saber cuantos
  //muertos hay
  if (estacion==NULL) {
    return;
  }

  for (int i=0; i <= estacion->contador; i++) {
    contar_muertos(estacion->descendientes[i], conteo_muertos);
  }

  for (int i = 0; i < estacion->contador; i++) {
    if (estacion->ocupantes[i]->hp_base <= 0) {
      conteo_muertos++;
    }
  }
}

//Luego de saber cuantos muertos hay, necesito hacer un arreglo de exactamente esas posiciones para meter dentro todos los ides de los muertos
//Hago la funcion de recoleccion de ids
void recoleccion_ids(NodoBTree *estacion, int *ids_muertos, int &posicion) {
  if (estacion == NULL) {
    return;
  }

  for (int i = 0; i <= estacion->contador; i++) {
    recoleccion_ids(estacion->descendientes[i], ids_muertos, posicion);
  }

  for (int i = 0; i < estacion->contador; i++) {
    if (estacion->ocupantes[i]->hp_base <= 0) {
      ids_muertos[posicion++] = estacion->ocupantes[i]->id_numerico;
    }
  }

}

//Ya con todos los ids dentro de el array, se hace la funcion formal de limpieza post combate
//simplemente recorre el array borrando los ids dentro. esto no se podia hacer con un simple recorrido post orden ya que
//reestructurar el arbol mientras se recorre (dos operaciones distintas a la vez, las cuales no son muy armoniosas entre si) es critico
//reisgo de destruir el arbol en pocas palabras

//disrupcion() se define mucho mas abajo, pero limpieza_post_conflicto
//la necesita aqui para ejecutar la reubicacion DIFERIDA al cierre del turno (fuera del recorrido).
void disrupcion(Operativo *enemigo, int nuevo_id);

// Recibe los enemigos disrupcionados del turno (objetivos_disrupcion) con su ID destino ya elegido
// por el jugador al usar la habilidad (ids_disrupcion, paralelo). Purga muertos y luego ejecuta las
// reubicaciones, que es lo unico que mueve el arbol y por eso va fuera del recorrido.
void limpieza_post_conflicto(Operativo **objetivos_disrupcion, int *ids_disrupcion, int n_disrupciones) {
  // aca es donde se juntan dos cosas importantes:
  // 1. borramos todos los que quedaron con hp <= 0 (y eso puede disparar underflow/merge en el Btree)
  // 2. aplicamos las reubicaciones de disrupcion que se pidieron durante el combate

  //me quedo solo con los objetivos que siguen vivos 
  //Alguno pudo morir por otro golpe del mismo turno, y reubicar un muerto -ya purgado- seria leer
  //memoria liberada. Por eso lo chequeo aca, antes de purgar.
  int vivos = 0;
  for (int i = 0; i < n_disrupciones; i++) {
    if (objetivos_disrupcion[i] != NULL && objetivos_disrupcion[i]->hp_base > 0) {
      objetivos_disrupcion[vivos] = objetivos_disrupcion[i];
      ids_disrupcion[vivos]       = ids_disrupcion[i];
      vivos++;
    }
  }

  int cantidad = 0;
  contar_muertos(Arbol, cantidad);

  if (cantidad > 0) {
    int ids_muertos[cantidad];
    int posicion = 0;
    recoleccion_ids(Arbol, ids_muertos, posicion);

    for (int i = 0; i < cantidad; i++) {
      eliminar_operativo(ids_muertos[i]);
    }
  }

  //Las reubicaciones van al final, fuera de todo recorrido (mueven el arbol).
  for (int i = 0; i < vivos; i++) {
    disrupcion(objetivos_disrupcion[i], ids_disrupcion[i]);
  }
}

void conteo_final(NodoBTree *estacion, int &conteo_NEON, int &conteo_OMEGA) { //Esta funcion es unicamente para el caso de empate en la raiz y desempate en base a quien tiene mas 
  // operativos vivos
  if (estacion == NULL) {
    return;
  }

  for (int i = 0; i <= estacion->contador; i++) {
    conteo_final(estacion->descendientes[i], conteo_NEON, conteo_OMEGA);
  }

  for (int i = 0; i < estacion->contador; i++) {
    if (estacion->ocupantes[i]->bando_perteneciente == 1 && estacion->ocupantes[i]->hp_base > 0) {
      conteo_NEON++;
    }
    else if (estacion->ocupantes[i]->bando_perteneciente == 2 && estacion->ocupantes[i]->hp_base > 0) {
      conteo_OMEGA++;
    }
  }
}

void limpieza_final(NodoBTree *estacion) { //Limpieza final de todos los nodos al terminar el programa. En esta limpieza no hacen falta reestructuraciones ya que 
  //lo unico que se quiere es destruir todos los datos.
  if (estacion == NULL) return;

  for (int i = 0; i <= estacion->contador; i++) {
    limpieza_final(estacion->descendientes[i]);
  }

  for (int i = 0; i < estacion->contador; i++) {
    delete estacion->ocupantes[i];
    estacion->ocupantes[i] = NULL;
  }

  delete estacion;
}

void imprimir_ocupantes(NodoBTree *nodo) { //helper para la auditoria visual, imprime todos los ocupantes del nodo
  for (int i = 0; i < nodo->contador; i++) {
    cout << nodo->ocupantes[i]->id_numerico;
    cout << "(" << (nodo->ocupantes[i]->bando_perteneciente == 1 ? "N" : "O") << ")";
    if (i < nodo->contador - 1) cout << " - ";
  }
}

void auditoria_visual(NodoBTree *estacion, string etiqueta, int nivel) {
  // muestra el arbol de forma linda con niveles y etiquetas (izq, med, der)
  // se usa despues de cada insercion para que el jugador vea donde cayo
  if (estacion == NULL) {
    return;
  }

  for (int i = 0; i < nivel; i++) cout << "  ";

  cout << etiqueta << ": ";
  imprimir_ocupantes(estacion);
  cout << endl;

  if (estacion_es_hoja(estacion)) return;

  for (int i = 0; i <= estacion->contador; i++) { //  para incluir el hijo mas a la derecha (contador+1 hijos en total
    string etiqueta_hijo;
    if (i == 0) {
      etiqueta_hijo = "HIJO < " + to_string(estacion->ocupantes[0]->id_numerico);
    }
    else if (i == estacion->contador) { 
      etiqueta_hijo = "HIJO > " + to_string(estacion->ocupantes[i-1]->id_numerico); 
    }
    else {
      etiqueta_hijo = "HIJO " + to_string(estacion->ocupantes[i-1]->id_numerico) + " < x < " +
      to_string(estacion->ocupantes[i]->id_numerico);
    }
    auditoria_visual(estacion->descendientes[i], etiqueta_hijo, nivel + 1);
  }

}

void mostrar_arbol() {
  if (Arbol == NULL) {
    cout << "[!] Arbol vacio. " << endl;
    return;
  }
  auditoria_visual(Arbol, "RAIZ", 0);
}
//forward declarations necesarias (funciones definidas mas adelante)
void aplicacion_de_danio(Operativo *atacante, NodoMunicion *arma_atacante,
                         Operativo *operativo_recibiente, int danio_extra);
int control_mental(Operativo *atacante); 
void informacion_de_enemigo();           
void menu_inspeccion_previa();           
void disrupcion(Operativo *enemigo, int nuevo_id);
void insertar_escudos_en_pila(Operativo *personaje);
void insertar_municiones_en_cola(Operativo *personaje);
Operativo *creacion_de_personaje(int bando, bool turno_heroe, int fase);
void plasma_pesado(Operativo *a_disparar,Operativo *enemigo);
void francotirador_gauss(Operativo *operativo_a_disparar,Operativo *enemigo);
void espada_de_iones(Operativo *operativo_a_disparar,Operativo *enemigo);
void granada_EMP(Operativo *operativo_a_disparar, NodoBTree *estacion); 
void inyector_de_malware(Operativo *operativo_a_disparar,Operativo *enemigo);

//aca le damos uso al costo_uso de las armas: cada disparo gasta 30 de municion base
//y el costo lo encarece en el porcentaje de sus primeros 2 digitos (ej costo 120 = 12% = gasto de 33)
int gasto_de_municion(int costo_uso) {
  int porcentaje = costo_uso;
  if (porcentaje < 0) porcentaje = 0; //un costo negativo no descuenta, seria regalar municion
  while (porcentaje > 99) porcentaje = porcentaje / 10; //me quedo con los primeros 2 digitos, esa es la convencion
  return 30 + (30 * porcentaje) / 100;
}

//mismo invento pero para los escudos: el peso agranda el desgaste de durabilidad por golpe
//(50 base mas el porcentaje de los primeros 2 digitos del peso, un escudo pesado se cansa mas rapido)
int desgaste_de_durabilidad(int peso) {
  int porcentaje = peso;
  if (porcentaje < 0) porcentaje = 0;
  while (porcentaje > 99) porcentaje = porcentaje / 10;
  return 50 + (50 * porcentaje) / 100;
}

//combate
//En caso de DISRUPCION devuelve el enemigo a reubicar (las demas ramas devuelven NULL) y escribe en
//nuevo_id_disrupcion el ID destino que el jugador elige AL USAR la habilidad. Ese par (enemigo, id)
//se difiere a limpieza_post_conflicto, que hace la reubicacion ya fuera del recorrido
Operativo *combate(NodoBTree *estacion, NodoMunicion *habilidad_a_usar,
             Operativo *operativo_a_disparar, int &nuevo_id_disrupcion) {

  //Busqueda de objetivo (id mas alto del nodo)
  int bando_atacante = operativo_a_disparar->bando_perteneciente;
  Operativo *enemigo = NULL;
  for (int i = estacion->contador - 1; i >= 0; i--) {
    Operativo *candidato = estacion->ocupantes[i];
    // Solo consideramos enemigos vivos (hp_base > 0) para no atacar a un
    // cadaver que aun no fue purgado por limpieza_post_conflicto().
    if (candidato->bando_perteneciente != bando_atacante &&
        candidato->hp_base > 0) {
      enemigo = candidato;
      break;
    }
  }
  if (enemigo == NULL) return NULL; // nodo sin enemigos vivos: nada que hacer

  //los predefinidos (LASER/EMP/RACIMO y las habilidades de heroe TROYANO/DISRUPCION) se reconocen por
  //tipo_blast. las armas del catalogo, por nombre_arma (su tipo_blast es Fuego_Directo/Precision/etc).
  string tipo   = habilidad_a_usar->tipo_blast;
  string nombre = habilidad_a_usar->nombre_arma;

  //troyano y disrupcion eligen su objetivo por id mas abajo (no el auto-objetivo del nodo), asi que
  //no anuncio un "-> enemigo" que podria no ser el real; el blanco lo dice control_mental/disrupcion
  bool elige_objetivo = (tipo == "TROYANO" || tipo == "DISRUPCION");
  cout << "[BLAST] " << operativo_a_disparar->nombre_clase
       << " (ID " << operativo_a_disparar->id_numerico << ") usa "
       << (nombre.empty() ? tipo : nombre); //verificador de si es basico o tine nombre
  if (!elige_objetivo)
    cout << " -> " << enemigo->nombre_clase
         << " (ID " << enemigo->id_numerico << ", HP " << enemigo->hp_base << ")";
  cout << endl;

  if (tipo == "LASER" || tipo == "EMP" || tipo == "RACIMO") {
    //blasts simples: el dano sale del campo dano del arma y aplicacion_de_danio se come los
    //escudos. Sin extra (danio_extra = 0).
    aplicacion_de_danio(operativo_a_disparar, habilidad_a_usar, enemigo, 0);

    //gasto de municion segun el costo_uso del blast y popeo si se agota. Solo toco el nodo de municion, no el arbol.
    habilidad_a_usar->municion -= gasto_de_municion(habilidad_a_usar->costo_uso); //el costo_uso encarece cada disparo
    if (habilidad_a_usar->municion <= 0) {
      pop_cola_municiones(operativo_a_disparar);
    }

  } else if (tipo == "TROYANO" && operativo_a_disparar->es_heroe) { //solo si es heroe; si no, no deberia tener un troyano encolado

    //el troyano es de un solo uso: se gasta tanto si hackea como si rebota en la inmunidad
    //(control_mental hace el mensajeo y elige el objetivo por id adentro)
    control_mental(operativo_a_disparar);
    pop_cola_municiones(operativo_a_disparar);

  } else if (tipo == "DISRUPCION" && operativo_a_disparar->es_heroe) {
    //la reubicacion mueve el arbol, asi que no se ejecuta aca (en pleno recorrido): se difiere a la
    //limpieza. pero el id destino se pide ahora, al usar la habilidad (es la gracia de la disrupcion)
    //pedir input no toca el arbol, asi que es seguro durante el recorrido; se valida que este libre

    //el jugador elige a quien reubicar (puede espiar antes), si no encuentra el id, se le repregunta
    menu_inspeccion_previa();
    bool elegido = false;
    while (!elegido) {
      cout << ">> ID del enemigo a reubicar: ";
      int id; blindaje_entrada(id);
      Operativo *reubicar = buscar_en_arbol(Arbol, id);
      if (reubicar == NULL) cout << "[!] Operativo " << id << " inexistente, intente de nuevo" << endl;
      else if (reubicar->bando_perteneciente == operativo_a_disparar->bando_perteneciente)
        cout << "[!] Operativo " << id << " es de tu bando; la disrupcion es solo contra enemigos" << endl;
      else if (reubicar->hp_base <= 0) cout << "[!] Operativo " << id << " es un muerto. Intente nuevamente" << endl;
      else { enemigo = reubicar; elegido = true; }
    }

    cout << "[DISRUPCION] " << operativo_a_disparar->nombre_clase << " reubicara a "
         << enemigo->nombre_clase << ". Elija su nuevo destino." << endl;
    do {
      cout << ">> Nuevo ID para la reubicacion (1-999, libre): "; //guards del input
      blindaje_entrada(nuevo_id_disrupcion);
      if (nuevo_id_disrupcion < 1 || nuevo_id_disrupcion > 999)
        cout << "[!] ID fuera de rango (1-999)." << endl;
      else if (busqueda_de_operativo(nuevo_id_disrupcion) != NULL)
        cout << "[!] Ese ID ya esta en uso. Elija otro." << endl;
    } while (nuevo_id_disrupcion < 1 || nuevo_id_disrupcion > 999 ||
             busqueda_de_operativo(nuevo_id_disrupcion) != NULL);
    //un solo uso, como el troyano: gasto el blast al dispararlo (popear la cola del atacante es
    //seguro aca, es dato del operativo y no toca el arbol)
    pop_cola_municiones(operativo_a_disparar);
    return enemigo;
  } else if (nombre == "Cañón de Plasma Pesado") {
    plasma_pesado(operativo_a_disparar, enemigo);
  } else if (nombre == "Rifle Francotirador Gauss") {
    francotirador_gauss(operativo_a_disparar, enemigo);
  } else if (nombre == "Espada de Iones") {
    espada_de_iones(operativo_a_disparar, enemigo);
  } else if (nombre == "Granada de Pulso Electromagnético") {
    granada_EMP(operativo_a_disparar, estacion);
  } else if (nombre == "Inyector de Malware") {
    inyector_de_malware(operativo_a_disparar, enemigo);
  } else {
    aplicacion_de_danio(operativo_a_disparar, habilidad_a_usar, enemigo, 0);
    habilidad_a_usar->municion -= gasto_de_municion(habilidad_a_usar->costo_uso); //gasto agrandado por el costo_uso
    if (habilidad_a_usar->municion <= 0) pop_cola_municiones(operativo_a_disparar);
  }
  //log post-combate: solo para armas que pegan al auto-objetivo del nodo. troyano y disrupcion eligen
  //su blanco por id y ya lo reportan ellos, asi que aca no muestro el HP del auto-objetivo (engania)
  if (!elige_objetivo) {
    cout << "[POST] " << enemigo->nombre_clase << " HP restante: " << enemigo->hp_base;
    if (enemigo->hp_base <= 0) cout << "  >> CAIDO";
    cout << endl;
  }

  return NULL;
}


//Recorrido de combate, inorden por nodos. cambio de disenio (iniciativa por rapidez): antes disparaba
//solo el bando del turno y el otro aguantaba hasta el suyo, ahora en cada nodo pelean los vivos de
//AMBOS bandos y el orden lo pone la rapidez (el mas rapido pega primero, y si de paso mata al lento ese
//ya no responde). Los que mueren NO se borran aca, quedan con hp<=0 y la limpieza los recoge al final
//del turno. en el recorrido solo toco datos del operativo (hp, absorcion, bando), nunca muevo punteros
//del arbol asi no rompo la iteracion

//tope de disrupciones por turno. No puede haber mas reubicaciones que operativos vivos, y el arbol
//nunca pasa de 60 inserciones, asi que con 64 sobra.
const int MAX_DISRUPCIONES_TURNO = 64;

//las disrupciones se difieren (ver combate): el enemigo a reubicar y el ID destino elegido por el
//jugador se van juntando en arrays paralelos que viajan por toda la recursion (out-params, igual que
//recoleccion_ids). Aca NO se reubica nada; eso lo hace limpieza_post_conflicto fuera del recorrido.
//Guardo el par (enemigo, id destino) sin repetir: dos atacantes pueden pegarle al mismo enemigo y
//reubicarlo dos veces seria use-after-free (y el arbol se rompe feo).
void registrar_disrupcion(Operativo *recibir, int id_disr, Operativo **objetivos_disrupcion,
                          int *ids_disrupcion, int &n_disrupciones) {
  if (recibir == NULL || n_disrupciones >= MAX_DISRUPCIONES_TURNO) return;
  for (int k = 0; k < n_disrupciones; k++) {
    if (objetivos_disrupcion[k] == recibir) return; //ya registrado, no lo duplico
  }
  objetivos_disrupcion[n_disrupciones] = recibir;
  ids_disrupcion[n_disrupciones]       = id_disr;
  n_disrupciones++;
}

//Resuelve el combate de un nodo. Junto a los ocupantes vivos de los dos bandos y los hago actuar en
//orden de rapidez. el hp lo reviso justo antes de que cada uno dispare (no antes de ordenar): si
//alguien mas rapido ya lo mato en este mismo nodo, el muerto no llega a responder (esa es la gracia de
//la iniciativa). No muevo el arbol aca: muertes y disrupciones se difieren a limpieza_post_conflicto
void combatir_en_nodo(NodoBTree *nodo, Operativo **objetivos_disrupcion,
                      int *ids_disrupcion, int &n_disrupciones) {
  if (nodo == NULL) return;

  bool en_conflicto = esta_en_conflicto(nodo);

 //copio los ocupantes y los ordeno de mas a menos rapido con un ordenamiento
  // insercion. si empatan en rapidez respeto el orden por
  //ID original, asi el desempate es siempre el mismo y no depende del azar
  Operativo *orden[4];
  int n = 0;
  for (int i = 0; i < nodo->contador; i++) {
    if (nodo->ocupantes[i] != NULL) orden[n++] = nodo->ocupantes[i];
  }
  for (int i = 1; i < n; i++) {
    Operativo *clave = orden[i];
    int j = i - 1;
    while (j >= 0 && orden[j]->rapidez < clave->rapidez) {
      orden[j + 1] = orden[j];
      j--;
    }
    orden[j + 1] = clave;
  }

  for (int t = 0; t < n; t++) {
    Operativo *atacante = orden[t];

    // no dispara si: esta muerto (lo mato uno mas rapido en este nodo), lo acaban de convertir
    // (recien_convertido evita que un hackeado dispare en el mismo turno) o se quedo sin municion
    if (atacante->hp_base <= 0 || atacante->recien_convertido) continue;
    if (cola_municiones_esta_vacia(atacante)) continue; //sin municion no dispara (no es error)

    if (en_conflicto) {
      //hay enemigos en el propio nodo: uso el frente de la cola (FIFO). El pop lo hace combate(),
      //nunca antes, para no dejar el puntero del arma colgando.
      NodoMunicion *arma = atacante->municiones_tope->frente;
      int id_disr = 0; //combate lo llena si fue disrupcion (ID destino que eligio el jugador)
      Operativo *recibir = combate(nodo, arma, atacante, id_disr);
      registrar_disrupcion(recibir, id_disr, objetivos_disrupcion, ids_disrupcion, n_disrupciones);
    }
    else if (nodo->descendientes[0] != NULL) {
      //nodo sin conflicto pero con hijos: todos pueden lanzar un ataque a los hijos para dinamizar el
      //combate (evitar estancamientos), alcanzandolos por puntero. Ojo: el enemigo se mide contra el
      //bando del atacante, no contra el del turno, porque ahora pelean los dos bandos
      for (int j = 0; j <= nodo->contador; j++) {
        NodoBTree *actual = nodo->descendientes[j];
        Operativo *enemigo_encontrado = NULL;
        for (int k = 0; k < actual->contador; k++) { //terible O(n^2) nooooo
          if (actual->ocupantes[k]->bando_perteneciente != atacante->bando_perteneciente && actual->ocupantes[k]->hp_base > 0) { //es enemigo y esta vivo
            enemigo_encontrado = actual->ocupantes[k];
            break;
          }
        }
        if (enemigo_encontrado) {
          NodoMunicion *arma = atacante->municiones_tope->frente;
          int id_disr = 0;
          Operativo *recibir = combate(actual, arma, atacante, id_disr);
          registrar_disrupcion(recibir, id_disr, objetivos_disrupcion, ids_disrupcion, n_disrupciones); //siempre registro disrupcion: en los combates que no haya, simplemente devuelve null
          break; //un solo ataque a hijos por operativo
        }
      }
    }
  }
}

void recorrer_y_combatir(NodoBTree *nodo,
                         Operativo **objetivos_disrupcion, int *ids_disrupcion, int &n_disrupciones) {
  if (nodo == NULL) return;

  //inorden por nodos: subarbol izquierdo, este nodo (sus ocupantes actuan juntos y ordenados por
  //rapidez adentro de combatir_en_nodo) y despues el resto de subarboles. El orden entre nodos no
  //cambia el combate (cada nodo resuelve su propio conflicto), lo que importa es el orden dentro del nodo
  recorrer_y_combatir(nodo->descendientes[0], objetivos_disrupcion, ids_disrupcion, n_disrupciones);
  combatir_en_nodo(nodo, objetivos_disrupcion, ids_disrupcion, n_disrupciones);
  for (int i = 1; i <= nodo->contador; i++) {
    recorrer_y_combatir(nodo->descendientes[i], objetivos_disrupcion, ids_disrupcion, n_disrupciones);
  }
}

// la secuencia por turno es asi: el jugador del turno inyecta y despues se pelea una vez (no un golpe
// por insercion). si el dado da 3, mete 3 operativos y recien ahi arranca el combate.
// insercion 1/2/3: metes el operativo y miras donde cayo con la auditoria
// combate: con todos adentro se recorre el arbol y pelean ambos bandos, cada nodo por rapidez
// solo despues del combate se hace la limpieza de los muertos y se reestructura el arbol
// recien ahi se mira si ya gano alguien (aniquilacion, dominio de raiz o llego al limite 60)

bool hay_dominio_raiz() { //helper que devuelve que hay dominio si todos los operativos del nodo son de mismo bando
  if (arbol_esta_vacio() || Arbol->contador <= 0) return false;
  int bando_dominante = 0;
  for (int i = 0; i < Arbol->contador; i++) {
    if (Arbol->ocupantes[i]->hp_base > 0) {
      bando_dominante = Arbol->ocupantes[i]->bando_perteneciente; 
      break;
    }
  }
  for (int i = 0; i < Arbol->contador; i++) {
    if (Arbol->ocupantes[i]->hp_base > 0 && Arbol->ocupantes[i]->bando_perteneciente != bando_dominante) return false;
  }
  return true;
}

int quien_es_dominante() {
  if (arbol_esta_vacio() || Arbol->contador <= 0) return 0;
  return (Arbol->ocupantes[0]->bando_perteneciente);
}

bool todos_aniquilados(NodoBTree *estacion,int bando_sobreviviente) {
  //se toma en cuenta el bando del primer ocupante en raiz
  //se hace en recorrido post orden
  if (estacion == NULL) return true;
  if (estacion->contador <= 0) {
    for (int i = 0; i <= estacion->contador; i++) {
      if (!todos_aniquilados(estacion->descendientes[i], bando_sobreviviente)) return false;
    }
    return true;
  }

  for (int i = 0; i < estacion->contador; i++) {
    if (estacion->ocupantes[i]->bando_perteneciente != bando_sobreviviente) return false;
  }

  for (int i = 0; i <= estacion->contador; i++) {
    if (!todos_aniquilados(estacion->descendientes[i], bando_sobreviviente)) return false;
  }

  return true;
}

int condicion_de_victoria(int dominio_raiz_bando, int dominio_raiz_turnos, int turnos_totales, int turno_actual) { //Dominio raiz bando solo toma valores entre 1 y 2 (define que bando esta en la raiz)
  //Hay tres condiciones de victoria: Aniquilacion (todo el bando contrario muere), Dominacion en la raiz (despues de tres turnos consecutivos), 
  //mas operativos de un bando que del otro luego del tope de inserciones
  if (arbol_esta_vacio()) return -1;

  if (dominio_raiz_turnos == 3) {
    cout << "============================================" << endl;
    cout << " VICTORIA del bando " << (dominio_raiz_bando == 1 ? "NEON" : "OMEGA") << " por DOMINIO DE RAIZ" << endl;
    cout << "============================================" << endl;
    mostrar_arbol();
    return dominio_raiz_bando; }
  //si al entrar a condicion_victoria, se detecta que hubo dominio de raiz ya por 3 turnos seguidos, se devuelve el bando
  //de los que han dominado la raiz y se acaba la partida, con ese bando como ganador
  if (turno_actual == turnos_totales) {
    int conteo_NEON = 0;
    int conteo_OMEGA = 0;
    int ganador = -1;
    conteo_final(Arbol, conteo_NEON, conteo_OMEGA);
    if (conteo_NEON > conteo_OMEGA) ganador = 1;
    else if (conteo_OMEGA > conteo_NEON) ganador = 2;
    //Si hay empate en conteo final, gana el bando al cual pertenezca el ocupante con mayor ID de la raiz
    else if (Arbol->contador > 0) ganador = Arbol->ocupantes[Arbol->contador - 1]->bando_perteneciente;
    cout << "============================================" << endl;
    cout << " VICTORIA del bando " << (ganador == 1 ? "NEON" : "OMEGA") << " por CONTEO FINAL" << endl;
    cout << "============================================" << endl;
    mostrar_arbol();
    return ganador;
  }
  //Si el turno actual es igual al ultimo turno y no sucedio dominio de raiz, se hace desempate por conteo de sobrevivientes
  if (Arbol->contador <= 0) return -1;
  int bando_sobreviviente = Arbol->ocupantes[0]->bando_perteneciente;
  if (todos_aniquilados(Arbol, bando_sobreviviente)) {
    cout << "============================================" << endl;
    cout << " VICTORIA del bando " << (bando_sobreviviente == 1 ? "NEON" : "OMEGA") << " por ANIQUILACION" << endl;
    cout << "============================================" << endl;
    mostrar_arbol();
    return bando_sobreviviente;
  }

  return -1;
}

int g_total_inserciones = 0; // contador global de inserciones (limite: 60)

//espia de un operativo: muestra el arbol y, dado un id, muestraa los datos del objetivo
//herramienta estrategica previa a inserir o a usar troyano/disrupcion
void informacion_de_enemigo() {
  cout << "============================================" << endl;
  cout << "        INTEL: espionaje de operativo" << endl;
  cout << "============================================" << endl;
  if (!arbol_esta_vacio()) mostrar_arbol();
  else {
    cout << "[!] Arbol esta vacio. Nadie a quien espiar" << endl;
    cout << ">> Retornando..." << endl;
    return;
  }
  cout << ">> ID del operativo a espiar: ";
  int id; blindaje_entrada(id);

  Operativo *objetivo = buscar_en_arbol(Arbol, id);
  if (objetivo == NULL) {
    cout << "[!] Operativo " << id << " inexistente en el arbol" << endl;
    return;
  }

  NodoMunicion *arma   = objetivo->municiones_tope->frente; //puede venir nula (cola vacia)
  NodoEscudo   *escudo = objetivo->escudos_tope->tope;      //puede venir nulo (sin escudos)

  cout << "-- Datos del objetivo [ID " << objetivo->id_numerico << "] --" << endl;
  cout << "  Nombre  : " << objetivo->nombre_clase << endl;
  cout << "  Bando   : " << (objetivo->bando_perteneciente == 1 ? "NEON" : "OMEGA") << endl;
  cout << "  Salud   : " << objetivo->hp_base << endl;
  cout << "  Rapidez : " << objetivo->rapidez << endl;
  cout << "  Ataque  : " << objetivo->ataque << endl;
  //arma a mostrar: si no hay municion encolada aviso, si el arma no tiene nombre (blast simple) muestro el tipo
  string arma_mostrada;
  if (arma == NULL)                   arma_mostrada = "sin municion encolada";
  else if (arma->nombre_arma.empty()) arma_mostrada = arma->tipo_blast; //el guard de verificar si es un arma simple o no
  else                                arma_mostrada = arma->nombre_arma;
  cout << "  Arma    : " << arma_mostrada << endl;
  if (escudo != NULL)
    cout << "  Escudo  : " << escudo->nombre_escudo << " (absorcion restante " << escudo->absorcion << ")" << endl;
  else
    cout << "  Escudo  : sin escudos apilados" << endl;
}



//menu opcional de inspeccion: deja espiar operativos del arbol hasta que el jugador decida continuar
//se reusa antes de cada insercion y antes de elegir objetivo de troyano/disrupcion
void menu_inspeccion_previa() {
  int decision = 0;
  do {
    cout << "[INTEL] Desea inspeccionar el arbol antes de continuar?" << endl;
    cout << "   1. Espiar un operativo" << endl;
    cout << "   2. Continuar" << endl;
    cout << ">> Opcion: ";
    blindaje_entrada(decision);
    if (decision == 1) informacion_de_enemigo();
    else if (decision != 2) cout << "[!] Opcion invalida, intente de nuevo" << endl;
  } while (decision != 2);
}

void limpiar_flags_conversion(NodoBTree *estacion) { //luego de combate, se limpian todos los booleanso de conversion para que no hayan confusiones proximas
  if (estacion == NULL) return;
  for (int i = 0; i < estacion->contador; i++) estacion->ocupantes[i]->recien_convertido = false;
  for (int i = 0; i <= estacion->contador; i++) limpiar_flags_conversion(estacion->descendientes[i]);
}

void modificar_operativo();

void reequipar_armas(NodoBTree *estacion) { //sucede que las armas pueden acabarse y los operativos quedar inertes sin poder hacer danio. cada par de turnos se reestablece para evitar inertes
  //y forzar combate/muertes
  //recorrido postorder por todo el arbol para reequipar armas a operativos sin ellas
  if (estacion == NULL) return;

  for (int i = 0; i <= estacion->contador; i++) {
    reequipar_armas(estacion->descendientes[i]);
  }

  for (int i = 0; i < estacion->contador; i++) {
    if (estacion->ocupantes[i]->hp_base > 0 && estacion->ocupantes[i]->municiones_tope->frente == NULL) {
      equipar_arma_desde_catalogo(estacion->ocupantes[i], estacion->ocupantes[i]->id_numerico); //reequipa automaticamente por hasheo de ids
    }
  }
}
 

void flujo_de_turnos() {
  const int LIMITE_INY = 60;

  int TURNOS_PRECOMBATE = 4; //4 turnos de solo inserciones pre-combate para evitar guerras cortas

  int TURNOS_TOTALES = 10;
  cout << "============================================" << endl;
  cout << "            OPERACION YGGDRASIL" << endl;
  cout << "============================================" << endl;
  cout << ">> Cuantos turnos jugaran? (No menos que 2 | Estrictamente un numero par; de no cumplir alguna de estas condiciones, se modificara automaticamente el numero introducido para satisfacerlas) ";
  blindaje_entrada(TURNOS_TOTALES);
  if (TURNOS_TOTALES < 2) TURNOS_TOTALES = 2; //minimo 2 para que ambos bandos jueguen y numero de turnos par para que ambos bandos jueguen la misma
  //cantidad de turnos
  else if (TURNOS_TOTALES % 2 != 0) TURNOS_TOTALES++; //simplemente se le suma uno (todo impar +1 se vuelve par)

  //en partidas cortas los 4 turnos pre-combate se acortan para que siempre quede fase de batalla
  if (TURNOS_PRECOMBATE >= TURNOS_TOTALES) TURNOS_PRECOMBATE = TURNOS_TOTALES / 2;

  //progresion por fases de reclutamiento y reglas de turno (se explica al jugador)
  cout << "[FASES] Reglas de reclutamiento de este combate:" << endl;
  cout << "   Turnos 1 y 2 : solo ESPECIES (tropa base)" << endl;
  cout << "   Turnos 3 en adelante : ESPECIES y PERSONAJES (elite)" << endl;
  cout << "   Turnos 5/6/9/10/13/14/17/18 : insercion de HEROE (solo heroes, 1 por turno)" << endl;
  cout << "[REGLAS DE TURNOS] Reglas de turno en este combate:" << endl;
  cout << "   Turnos de 1 a " << TURNOS_PRECOMBATE << ": Solo inserciones" << endl;
  cout << "   Turnos > " << TURNOS_PRECOMBATE << ": Inserciones + combate" << endl;
  cout << "[IMPORTANTE] : Ambos bandos atacan en todos los turnos post turnos insercion" << endl;

  int bando_dominante     = 0; //bando que viene dominando la raiz (0 = nadie / raiz mixta)
  int dominio_raiz_turnos = 0; //turnos seguidos que lleva ese bando solo en la raiz

  int bando_inicial = coin_flip();
  cout << "[COIN FLIP] Empieza el bando "
       << (bando_inicial == 1 ? "NEON (1)" : "OMEGA (2)") << endl;
  pausar(); // que el jugador lea las reglas de fases y el coin flip antes de arrancar

  for (int turno = 1; turno <= TURNOS_TOTALES; turno++) {

    limpiar_terminal(); // cada turno arranca en pantalla limpia (si la limpieza esta activa)

    bool insercion_heroe = (turno == 5 || turno == 6 || turno == 9 || turno == 10 || turno == 13 || turno == 14 || turno == 17 || turno == 18);
    //cambio aca: ahora como los turno heroe se siguen, no sucde que todos los turno heroe le
    //caian a un solo bndo. tambien fueron extendidos los turnos heroe, para contemplar casos de partidas +10 turnos (se puedan usar ms disrupciones y controles mantal de forma que se dinamice la jugabilidad)

    //fase de reclutamiento del turno normal: turnos 1-2 solo especies (1), de 3 en adelante +personajes (2)
    int fase = (turno <= 2) ? 1 : 2;

    //durante la fase pre-combate solo se inyecta: no se pelea ni se cuenta el dominio de raiz
    bool pre_combate = (turno <= TURNOS_PRECOMBATE);

    //alternancia estricta: T1 el inicial, T2 el contrario, T3 el inicial...
    int bando_activo = ((turno % 2) == 1) ? bando_inicial
                                          : (bando_inicial == 1 ? 2 : 1);

    // aca metemos la opcion de modificar antes de inyectar y pelear
    // es una forma de integrar el crud viejo a la jugabilidad de la guerra
    // el jugador puede tunear stats, cambiar bandos, agregar escudos raros, etc antes del turno
    //Esta es una fina forma de integrar el crud a la jugabilidad
    //Previo a cada turno, se le da la opcion al jugador de hacer modificaciones tipo crud
    cout << "[*] Desea modificar algun operativo antes del turno?" << endl;
    cout << "[!] Esto incluye modificaciones en: " << endl;
    cout << "Operativos" << endl;
    cout << "Sus escudos" << endl;
    cout << "Sus armas" << endl;
    int directriz_elegida = 0;
    do {
      cout << "1. Modificar operativo" << endl;
      cout << "2. Continuar con el turno" << endl;
      cout << ">> Introduzca su eleccion: ";
      blindaje_entrada(directriz_elegida);
      switch (directriz_elegida) {
        case 1: 
          {
            modificar_operativo();
            break;
          }
        case 2: break;
        default: cout << "[!] Decision invalida. Intente nuevamente" << endl;
      }
    } while (directriz_elegida != 2);

    if (turno % 2 == 0 && turno != 0 && turno != 2) {
      //A partir del turno 4 y todos los turnos pares posteriores, los operativos vivos y sin armas (inertes) seran reabastecidos para dinamizar combate
      reequipar_armas(Arbol);
    }

    if (turno == TURNOS_PRECOMBATE + 1) {
      cout << "[!] Primer turno post-insercion alcanzado" << endl;
      cout << "QUE EMPIECE EL COMBATE!!" << endl;
    }

    cout << "============================================" << endl;
    cout << " TURNO " << turno << "/" << TURNOS_TOTALES << " | Bando "
         << (bando_activo == 1 ? "NEON" : "OMEGA")
         << " | Inserciones: " << g_total_inserciones << "/" << LIMITE_INY << endl;
    cout << "============================================" << endl;

    //insercion: lo unico que cambia entre turno normal y turno de heroe (el heroe recibe sus
    //habilidades troyano/disrupcion dentro de clasificar_y_equipar_por_id)
    if (insercion_heroe) {
      //el heroe tambien cuenta para el cupo de 60: si ya se lleno, no se inyecta (igual que la tropa)
      if (g_total_inserciones >= LIMITE_INY) {
        cout << "[LIMITE] Cupo de " << LIMITE_INY
             << " inserciones globales alcanzado. El heroe no entra." << endl;
      } else {
        cout << "[HEROE] Turno de insercion de heroe" << endl;
        cout << "[INYECCION] 1/1 | Bando " << (bando_activo == 1 ? "NEON" : "OMEGA") << endl;
        menu_inspeccion_previa(); //espiar el arbol antes de inserir el heroe, si se quiere
        Operativo *nuevo = creacion_de_personaje(bando_activo, true, fase);
        if (nuevo != NULL) {
          g_total_inserciones++;
          cout << "[+] ID " << nuevo->id_numerico
               << " inyectado. Total: " << g_total_inserciones << "/" << LIMITE_INY << endl;
          mostrar_arbol();
        }
        else {
          cout << "[!] Error. Hubieron problemas durante la insercion o se eligio un id que ya estaba en uso. Se pierde tu insercion." << endl;
          cout << "Total: " << g_total_inserciones << "/" << LIMITE_INY << endl;
        }
      }
    } else {
      int tirada = dado_insercion(); // 1, 2 o 3
      cout << "[DADO] Resultado: " << tirada << " operativo(s) a inyectar" << endl;
      for (int iny = 0; iny < tirada; iny++) {
        if (g_total_inserciones >= LIMITE_INY) {
          cout << "[LIMITE] Cupo de " << LIMITE_INY
               << " inserciones globales alcanzado. Cerrando puertas." << endl;
          break;
        }
        cout << "[INYECCION] " << (iny + 1) << "/" << tirada
             << " | Bando " << (bando_activo == 1 ? "NEON" : "OMEGA") << endl;
        menu_inspeccion_previa(); //espiar el arbol antes de inserir, si se quiere
        Operativo *nuevo = creacion_de_personaje(bando_activo, false, fase);
        if (nuevo != NULL) {
          g_total_inserciones++;
          cout << "[+] ID " << nuevo->id_numerico
               << " inyectado. Total: " << g_total_inserciones << "/" << LIMITE_INY << endl;
          mostrar_arbol();
        }
        else {
          cout << "[!] Error. Hubieron problemas durante la insercion o se eligio un id que ya estaba en uso. Se pierde tu insercion." << endl;
          cout << "Total: " << g_total_inserciones << "/" << LIMITE_INY << endl;
        }
        // NULL = ID duplicado o cancelacion; el dado pierde esa bala
        // esto es importante porque si el jugador elige mal el id se le "gasta" la insercion del dado
      }
    }

    //combate: ya con todos dentro, recorro y peleo. Los arrays paralelos juntan las disrupciones del
    //turno (enemigo + ID destino elegido al usarlas) para reubicarlas despues, fuera del recorrido.
    Operativo *objetivos_disrupcion[MAX_DISRUPCIONES_TURNO];
    int ids_disrupcion[MAX_DISRUPCIONES_TURNO];
    int n_disrupciones = 0;
    limpiar_flags_conversion(Arbol);
    if (!pre_combate) {
      //combate simetrico: pelean ambos bandos (el bando_activo solo definio quien INYECTO este turno);
      //la iniciativa dentro de cada nodo la resuelve la rapidez, no de quien es el turno.
      cout << "[COMBATE] Iniciando fase de batalla del turno " << turno << endl;
      recorrer_y_combatir(Arbol, objetivos_disrupcion, ids_disrupcion, n_disrupciones);
      cout << "[COMBATE] Fase de batalla concluida" << endl;
    } else {
      cout << "[PRE-COMBATE] Turno " << turno << " de solo inserciones (aun sin batalla)" << endl;
    }

    //limpieza: purga muertos (con sus merge/borrow) y reubica las disrupciones del turno
    cout << "[LIMPIEZA] Purgando operativos caidos (HP <= 0)" << endl;
    limpieza_post_conflicto(objetivos_disrupcion, ids_disrupcion, n_disrupciones);
    mostrar_arbol();

    //victorias: no se evaluan hasta que ambos bandos jugaron al menos un turno
    if (turno < 2) {
      cout << "[SISTEMA] Turno " << turno
           << " completado. Esperando al bando contrario antes de evaluar victorias" << endl;
      pausar(); // leer el turno antes de que el siguiente limpie la pantalla
      continue;
    }

    if (arbol_esta_vacio()) {
      cout << "[FIN] Aniquilacion mutua: el arbol quedo vacio. EMPATE" << endl;
      return;
    }

    //seguimiento del dominio de raiz: si un bando se queda solo en la raiz, cuento turnos seguidos;
    //si la raiz se vuelve mixta o cambia de dueno, reinicio la racha. condicion_de_victoria declara
    //ganador al llegar a 3.
    //en la fase pre-combate no se acumula dominio de raiz: si no, una guerra podria cerrarse por
    //posicion antes del primer disparo (que es justo lo que la fase pre-combate quiere evitar)
    if (pre_combate) {
      bando_dominante = 0;
      dominio_raiz_turnos = 0;
    } else if (hay_dominio_raiz()) {
      int dom = quien_es_dominante();
      if (dom == bando_dominante) {
        dominio_raiz_turnos++;
      } else {
        bando_dominante = dom;
        dominio_raiz_turnos = 1;
      }
      cout << "[RAIZ] Bando " << (bando_dominante == 1 ? "NEON" : "OMEGA")
           << " domina la raiz (" << dominio_raiz_turnos << "/3)" << endl;
    } else {
      bando_dominante = 0;
      dominio_raiz_turnos = 0;
    }

    //guard para evitar aniquilacion en precombate
    if (!pre_combate) {
      int resultado = condicion_de_victoria(bando_dominante, dominio_raiz_turnos, TURNOS_TOTALES, turno);
      if (resultado == 1 || resultado == 2) {
        return;
      }
    }

    if (g_total_inserciones >= LIMITE_INY) {
      int cNeon = 0, cOmega = 0; conteo_final(Arbol, cNeon, cOmega);
      //gana el bando con mas operativos vivos. si empatan, desempata el dueno del ID mas alto de la raiz
      //(el ultimo ocupante). si el arbol quedo vacio no hay a quien coronar, asi que -1 = empate
      int ganador;
      if (cNeon > cOmega)      ganador = 1; //mas neon vivos
      else if (cOmega > cNeon) ganador = 2; //mas OMEGA vivos
      else if (Arbol != NULL && Arbol->contador > 0)
        ganador = Arbol->ocupantes[Arbol->contador - 1]->bando_perteneciente; //empate: manda la raiz
      else ganador = -1; //arbol vacio
      cout << "============================================" << endl;
      cout << " [LIMITE 60] Cupo de inyecciones alcanzado. Conteo final: NEON " << cNeon << " | OMEGA " << cOmega << endl;
      if (ganador == 1 || ganador == 2)
        cout << " VICTORIA del bando " << (ganador == 1 ? "NEON" : "OMEGA") << endl;
      else
        cout << " EMPATE" << endl;
      cout << "============================================" << endl;
      mostrar_arbol();
      return;
    }

    pausar(); // fin del turno sin cierre: leer el resultado antes de que el siguiente limpie la pantalla
  } //fin del bucle de turnos
}

void insertar_escudos_en_pila(Operativo *personaje) { 
  // identificar cuantos y que escudos necesita segun su clase ya asignada
  //Solo 1 escudo a cada operativo debido a las reglas del juego
  int cantidad = 0;
  int tipo = 0;
  int absorcion = 0;
  int durabilidad = 0;
  int costo_uso = 0;

  switch (
      personaje
          ->clase_tipo) { // se hace un switch para las clases que son 1, 2 o 3
  case 1:                 // juggernatu
    cantidad = 1;
    tipo = 1; // fisico
    absorcion = 30;
    durabilidad = 50;
    costo_uso = 25;
    break;
  case 2: // ejecutor
    cantidad = 1;
    tipo = 2; // antiplasma
    absorcion = 40;
    durabilidad = 30;
    costo_uso = 40;
    break;
  case 3:         // hacker osea espectro
    cantidad = 0; // no tiene escudos iniciales
    break;
  }

  // crear y apilar los escudos, es decir, el push
  for (int i = 0; i < cantidad; i++) {
    NodoEscudo *nuevo_escudo = new NodoEscudo();

    // generamos un ID aleatorio para el escudo entre 1000 y 9999 para que se
    // puedan identificar a la hora de buscarlos
    //v erificadr de que el id no se repita
    bool identificador_valido = false;
    int identificador_nuevo;
    while (!identificador_valido) {
      identificador_nuevo = rand() % 9000 + 1000;
      bool resultado = el_id_en_equipo_serepite(identificador_nuevo, personaje, "escudo");
      if (!resultado) identificador_valido = true;
      else continue;
    }
    nuevo_escudo->identificador_escudo = identificador_nuevo;
    nuevo_escudo->tipo_escudo = (tipo == 1) ? "FISICO" : "ANTIPLASMA";
    nuevo_escudo->absorcion = absorcion;
    nuevo_escudo->durabilidad = durabilidad;
    nuevo_escudo->peso = costo_uso;
    push_pila_escudos(personaje, nuevo_escudo);
  }
}

void insertar_municiones_en_cola(Operativo *personaje) {
  int cantidad = 1;

  //un operativo "random" (no heroe) nunca recibe troyano ni disrupcion: esos son exclusivos de heroes

  for (int i = 0; i < cantidad; i++) {
    // creamos el nodo de la municion (el blast)
    NodoMunicion *nueva_municion = new NodoMunicion();

    //blast al azar entre los tres permitidos para tropa
    string nombres_blast[3] = {"LASER", "EMP", "RACIMO"};
    nueva_municion->tipo_blast = nombres_blast[rand() % 3];
    nueva_municion->sig_municion = NULL;

    //lo mismo aca: verificador de si existe otro ya igual

    bool identificador_valido = false;
    int identificador_nuevo;
    while (!identificador_valido) {
      identificador_nuevo = rand() % 9000 + 1000;
      bool resultado = el_id_en_equipo_serepite(identificador_nuevo, personaje, "arma");
      if (!resultado) identificador_valido = true;
      else continue;
    }
    nueva_municion->identificador_municion = identificador_nuevo;

    if (nueva_municion->tipo_blast == "LASER") {
      nueva_municion->daño = 100;
      nueva_municion->municion = 75;
      nueva_municion->costo_uso = 20;
    } else if (nueva_municion->tipo_blast == "EMP") {
      nueva_municion->daño = 120;
      nueva_municion->municion = 50;
      nueva_municion->costo_uso = 30;
    } else { // RACIMO
      nueva_municion->daño = 80;
      nueva_municion->municion = 150;
      nueva_municion->costo_uso = 15;
    }

    push_cola_municiones(personaje, nueva_municion);
  }
}

// esto del XOR de fortaleza y danio es clave pa entender como funciona el ataque
// en los archivos de entidades cada plantilla trae dos columnas de poder
// Fortaleza y Danio. Pero NUNCA vienen las dos con numero a la vez. Una trae el valor y la otra un "-"
// es como un XOR: o una o la otra, nunca ambas.
// fortaleza y danio son lo mismo en el fondo: el poder de golpe de la unidad. El archivo los separa en dos columnas solo por lore
// (los aliados ponen su poder bajo "Fortaleza" y los enemigos/monstruos bajo "Danio", como dicen los comentarios de los txt)
// o sea que la columna que usas es solo una pista del bando "natural" de la plantilla, pero el numero significa lo mismo en los dos casos
// como el combate necesita un solo valor de ataque (el danio que se inflige es ataque menos la absorcion del escudo),
// andar con dos columnas separadas seria un dolor. Por eso colapsamos el XOR en un solo campo 'ataque' en el constructor del Operativo:
// despues de eso toda la logica de combate usa solo 'ataque' y se olvida de las dos columnas originales.
// (en el modo personalizado el jugador hace este XOR a mano: pone el ataque y elige en que columna cae, la otra queda en cero)
// el bando real del operativo lo decide el jugador (el coin flip + de que bando es el turno), NO la columna del archivo.
// la columna solo sugiere un bando tematico. La funcion de abajo nomas expone esa pista (para mostrarla si el jugador quiere espiar), pero el juego no obliga a respetarla

void aplicacion_de_danio(Operativo *atacante, NodoMunicion *arma_atacante, Operativo *operativo_recibiente, int danio_extra = 0) { //descripcion de todas las dinamicas de escudos
  //Esta seccion es a libre creatividad de los desarrolladores (los 3 pelagatos del equipo) para hacer la jugabilidad mas dinamica
  //Aqui las hay que contemplar todas las posibilidades de absorcion de escudos (cada escudo tiene una absorcion diferente y una dinamica diferente)
  // el orden es importante: primero resistencia %, despues absorcion del escudo, y el danio_extra perfora despues de la resistencia
  int ataque = arma_atacante->daño + atacante->ataque; // XOR: el stat de combate del operativo es 'ataque', no 'dano'
  NodoEscudo *escudo_recibiente = operativo_recibiente->escudos_tope->tope;

  if (escudo_recibiente == NULL) {
    operativo_recibiente->hp_base = operativo_recibiente->hp_base - (ataque + danio_extra); //danio convencional
    return;
  }

  bool campo_deflector = false;

  //Resistencia PORCENTUAL de la durabilidad: porcentaje = durabilidad DIV 10.
  //Ese porcentaje del ataque lo absorbe la resistencia antes de tocar la absorcion del escudo.
  double resistencia = escudo_recibiente->durabilidad / 10.0; // porcentaje (0..100)
  if (resistencia > 100.0) resistencia = 100.0;
  if (resistencia < 0.0) resistencia = 0.0;
  int absorbido_resistencia = (int)(ataque * (resistencia / 100.0));
  ataque = ataque - absorbido_resistencia;
  ataque = ataque + danio_extra;

  if (escudo_recibiente->nombre_escudo == "Barrera de Energía Cinética") {
    //Categoria "escudo personal". Lo pensare como un escudo 100% simple que absorbe unicamente el dano personal
    escudo_recibiente->absorcion = escudo_recibiente->absorcion - ataque;
  }

  else if (escudo_recibiente->nombre_escudo == "Proyector de Campo Deflector") {
    //Este es de categoria EScudo_Area. Ideal para tanquear ataques en area.
    //Pero primero, hare una verificacion de si el arma atacante ataca en area, ya que de no serlo asi, no me sirve de nada
    if (arma_atacante->nombre_arma == "Granada de Pulso Electromagnético") {
      //Necesito tanquear a todos los aliados en mi nodo  (este es el UNICO bucle de area. granada_EMP ya no itera)
      int bando_atacante = atacante->bando_perteneciente;
      NodoBTree *estacion = buscar_estacion(Arbol, operativo_recibiente);
      campo_deflector = true;
      if (estacion != NULL) {
        for (int i = 0; i < estacion->contador; i++) { //tanqueo en todos los operativos de la estacion
          //Aqui no hace falta tanquear exclusivamente en el "escudo_recibiente" ya que en el bucle se incluiria bajo cualquier circunstancia
          //Ese escudo
          if (estacion->ocupantes[i]->bando_perteneciente != bando_atacante &&
              estacion->ocupantes[i]->hp_base > 0 &&
              estacion->ocupantes[i]->escudos_tope->tope != NULL) { //null-check del escudo de cada ocupante
            estacion->ocupantes[i]->escudos_tope->tope->absorcion = estacion->ocupantes[i]->escudos_tope->tope->absorcion - ataque;
            if (estacion->ocupantes[i]->escudos_tope->tope->absorcion <= 0) {
              estacion->ocupantes[i]->hp_base = estacion->ocupantes[i]->hp_base + estacion->ocupantes[i]->escudos_tope->tope->absorcion;
              pop_pila_escudos(estacion->ocupantes[i]); //Como aqui ya hago el pop, no puedo hacer doble pop abajo.
            }
            else {
              estacion->ocupantes[i]->escudos_tope->tope->durabilidad = estacion->ocupantes[i]->escudos_tope->tope->durabilidad - desgaste_de_durabilidad(estacion->ocupantes[i]->escudos_tope->tope->peso); //el peso agranda el desgaste
              if (estacion->ocupantes[i]->escudos_tope->tope->durabilidad < 0) estacion->ocupantes[i]->escudos_tope->tope->durabilidad = 0;
            }
          }
          else if (estacion->ocupantes[i]->bando_perteneciente != bando_atacante &&
                   estacion->ocupantes[i]->hp_base > 0 && estacion->ocupantes[i]->escudos_tope->tope == NULL) {
            //Caso de que sea del equipo contrario pero no tiene escudos
            estacion->ocupantes[i]->hp_base = estacion->ocupantes[i]->hp_base - ataque;
          }
        }
      }
    }

    else {
      //El arma atacante no es un arma de dano de area
      //Solo recibe el operativo recibiente
      escudo_recibiente->absorcion = escudo_recibiente->absorcion - ataque;
    }
  }

  else if (escudo_recibiente->nombre_escudo == "Blindaje Reactivo") {
    //La palabra "reactivo" me evoca un escudo que hace dano al rival atacante
    //es decir, al recibir dano, le devuelve un pequeno porcentaje de ese dano al atacante. Como el thorns de minecraft
    int radioactividad = absorbido_resistencia; //devuelve al atacante el mismo dano (porcentual) que la resistencia absorbio
    escudo_recibiente->absorcion = escudo_recibiente->absorcion - ataque;
    NodoEscudo *escudo_atacante = atacante->escudos_tope->tope;
    if (escudo_atacante == NULL) {
      atacante->hp_base = atacante->hp_base - radioactividad;
    } else {
      escudo_atacante->absorcion = escudo_atacante->absorcion - radioactividad;
      if (escudo_atacante->absorcion <= 0) {
        atacante->hp_base = atacante->hp_base + escudo_atacante->absorcion;
        pop_pila_escudos(atacante);
      }
    }
  }

  else if (escudo_recibiente->nombre_escudo == "Cortafuegos Cuántico") {
    // este es el anti-troyano. si tiene este escudo es inmune al control mental
    // la inmunidad se chequea en la funcion del troyano (la que viene despues)
    // aparte de eso solo absorbe normal. y si, este escudo esta bastante op
    escudo_recibiente->absorcion = escudo_recibiente->absorcion - ataque;
  }

  else if (escudo_recibiente->nombre_escudo == "Módulo de Camuflaje Óptico") {
    //Este pertenece a la categoria "evasion", asi que evadira un 30% del dano + la absorcion en el dano restante
    ataque = ataque - (int)(ataque * 0.30); // evasion porcentual del 30%
    escudo_recibiente->absorcion = escudo_recibiente->absorcion - ataque;
  }

  else {
    //No es ninguno de los .txt, entonces es alguno fisico o antiplasma (de los basicos).
    //Solo recibe el danio
    escudo_recibiente->absorcion = escudo_recibiente->absorcion - ataque;
  }

  //El escudo solo se rompe si su absorcion se consumio por completo. el sobrante negativo baja el HP
  if (!campo_deflector && escudo_recibiente->absorcion <= 0) {
    operativo_recibiente->hp_base = operativo_recibiente->hp_base + escudo_recibiente->absorcion;
    pop_pila_escudos(operativo_recibiente);
  }
  else if (!campo_deflector) {
    escudo_recibiente->durabilidad = escudo_recibiente->durabilidad - desgaste_de_durabilidad(escudo_recibiente->peso); //el peso del escudo decide cuanto se desgasta por golpe
    if (escudo_recibiente->durabilidad < 0) escudo_recibiente->durabilidad = 0;
  }
}

//el enemigo lo elige el jugador adentro (por id, puede espiar antes): se hackea a quien quiera del arbol
//devuelve 1 si hackeo y -1 si reboto en la inmunidad del cortafuegos; en ambos casos el troyano se gasta
int control_mental(Operativo *atacante) {
  cout << "[TROYANO] Elija a quien hackear" << endl;
  menu_inspeccion_previa();

  while (true) {
    cout << ">> ID del enemigo a controlar: ";
    int id; blindaje_entrada(id);

    Operativo *objetivo = buscar_en_arbol(Arbol, id);
    if (objetivo == NULL) {
      cout << "[!] Operativo " << id << " inexistente, intente de nuevo" << endl;
      continue;
    }
    if (objetivo->bando_perteneciente == atacante->bando_perteneciente) {
      //Que sentido tiene que ataque al del mismo bando??
      cout << "[!] Operativo " << id << " es del mismo bando, elija a algun enemigo" << endl;
      continue;
    }
    if (objetivo->hp_base <= 0) {
      //objetivo muerto. no se pueden seleccionar muertos
      cout << "[!] Operativo " << id << " es un muerto. Intente nuevamente" << endl;
      continue;
    }
    //inmunidad: solo el cortafuegos cuantico la da; sin escudo no hay inmunidad (null-check antes de leerlo)
    if (objetivo->escudos_tope->tope != NULL &&
        objetivo->escudos_tope->tope->nombre_escudo == "Cortafuegos Cuántico") {
      cout << "[TROYANO] " << objetivo->nombre_clase
           << " es inmune (Cortafuegos Cuantico): el troyano se gasta sin efecto" << endl;
      return -1;
    }
    objetivo->bando_perteneciente = atacante->bando_perteneciente;
    objetivo->recien_convertido = true;
    cout << "[TROYANO] " << objetivo->nombre_clase
         << " hackeado: ahora pelea para el bando "
         << (objetivo->bando_perteneciente == 1 ? "NEON" : "OMEGA") << endl;
    return 1;
  }
}

//Helpers de clonado para la disrupcion: copian la pila de escudos y la cola de municiones
//preservando el orden original. Se usan tambien cuando cambias ID en el modificar.
void clonar_escudos(Operativo *destino, NodoEscudo *origen_tope) {
  if (origen_tope == NULL) return;
  clonar_escudos(destino, origen_tope->siguiente_escudo); // primero el fondo de la pila (recursion)
  NodoEscudo *copia = new NodoEscudo(*origen_tope);       // copia profunda de los campos
  copia->siguiente_escudo = NULL;
  push_pila_escudos(destino, copia);                      // al subir la recursion, el tope original queda en el tope
}

void clonar_municiones(Operativo *destino, NodoMunicion *origen_frente) {
  NodoMunicion *actual = origen_frente;
  while (actual != NULL) { // de frente a final: push_cola preserva el orden
    NodoMunicion *copia = new NodoMunicion(*actual);
    copia->sig_municion = NULL;
    push_cola_municiones(destino, copia);
    actual = actual->sig_municion;
  }
}

// El nuevo_id ya se pidio al jugador cuando se uso la disrupcion (en combate); aqui solo se ejecuta
// la reubicacion, que es lo que mueve el arbol y por eso se difiere al cierre del turno.
// esto es clave porque si movemos el arbol mientras estamos recorriendolo en combate se rompe todo
void disrupcion(Operativo *enemigo, int nuevo_id) {
  cout << "[DISRUPCION] Reubicando a " << enemigo->nombre_clase << " al ID " << nuevo_id << endl;
  if (busqueda_de_operativo(nuevo_id) != NULL) {
    cout << "[DISRUPCION] El ID " << nuevo_id << " quedo ocupado. Reubicacion abortada." << endl;
    return;
  }
  //Clono al enemigo con el ID nuevo, copiando TODOS sus escudos y municiones
  Operativo *reinsertar = new Operativo(nuevo_id, enemigo->nombre_clase, enemigo->bando_perteneciente, enemigo->hp_base, enemigo->clase_tipo, enemigo->fortaleza, enemigo->daño, enemigo->rapidez, enemigo->es_heroe);
  reinsertar->ataque = enemigo->ataque;
  reinsertar->salud  = enemigo->salud;
  clonar_escudos(reinsertar, enemigo->escudos_tope->tope);
  clonar_municiones(reinsertar, enemigo->municiones_tope->frente);
  eliminar_operativo(enemigo->id_numerico); //elimino el original
  ordenacion_en_arbol(reinsertar);          //reinserto en la nueva posicion
  cout << "[DISRUPCION] " << reinsertar->nombre_clase << " reubicado al ID " << nuevo_id << endl;
}

//De aqui para abajo, armas
//El atributo de municion servira de la siguiente manera: Cada golpe resta el gasto que calcule gasto_de_municion (30 base mas lo que
//encarezca el costo_uso del arma). Si la municion queda en 0 el arma se elimina (se popea)

// importante: toda esta logica de combate asume que cada operativo tiene 1 solo escudo y 1 sola arma
// estaria bueno poner verificadores pa no tener que asumir eso todo el tiempo, es medio arbitrario

void granada_EMP(Operativo *atacante, NodoBTree *estacion) {
  //Esta granada afecta a todos los enemigos presentes en el nodo en una modalidad "area"
  //El bucle de area vive ahora dentro de aplicacion_de_danio (rama del Proyector de Campo Deflector)
  //aqui solo se elige el objetivo primario y se delega
  if (estacion == NULL || atacante->municiones_tope->frente == NULL) return; // null-check de municion/estacion
  NodoMunicion *busqueda = atacante->municiones_tope->frente;
  if (busqueda->nombre_arma != "Granada de Pulso Electromagnético") return;

  int bando_aliado = atacante->bando_perteneciente;
  //objetivo primario: enemigo vivo de mayor ID del nodo (la dispersion en area la hace aplicacion_de_danio)
  Operativo *objetivo = NULL;
  for (int i = estacion->contador - 1; i >= 0; i--) {
    if (estacion->ocupantes[i]->bando_perteneciente != bando_aliado &&
        estacion->ocupantes[i]->hp_base > 0) { objetivo = estacion->ocupantes[i]; break; }
  }
  if (objetivo == NULL) return;
  //Aqui hare doble guard: se que en aplicacion de danio ya esta el guard de si el recibiente tiene escudo deflector, pero aqui tambien necesito
  //guard para el else
  if (objetivo->escudos_tope->tope != NULL && objetivo->escudos_tope->tope->nombre_escudo == "Proyector de Campo Deflector") {
    aplicacion_de_danio(atacante, busqueda, objetivo, 0);
    busqueda->municion = busqueda->municion - gasto_de_municion(busqueda->costo_uso); //aqui deberia entrar en aplicacion, caer en el else if de si el recibiente tiene campo deflector y tanquear a todo el team
  } else { //pero en este else no puedo hacer una iteracion sin antes verificarn que no solo el objetivo no tiene campo deflector, si no que 
    //ningun enemigo en el nodo tiene campo deflector (de ser asi, entraria en el que tiene campo deflector y se corre otro bucle dentro de aplicaicon de danio 
    //generando un desastre)
    bool ningun_enemigo_tiene_campo_deflector = true;
    for (int i = 0; i < estacion->contador; i++) {
      if (estacion->ocupantes[i]->bando_perteneciente != bando_aliado && estacion->ocupantes[i]->hp_base > 0 &&
          estacion->ocupantes[i]->escudos_tope->tope != NULL && estacion->ocupantes[i]->escudos_tope->tope->nombre_escudo == "Proyector de Campo Deflector") {
        ningun_enemigo_tiene_campo_deflector = false;
        break;
      }
    }
    //si ninguno tiene, aplico bucle de manera segura
    //si alguno tiene, le hago aplicacion de danio al que lo tenga. solucion simpke
    if (ningun_enemigo_tiene_campo_deflector) {
      for (int i = 0; i < estacion->contador; i++) {
        if (estacion->ocupantes[i]->bando_perteneciente != bando_aliado && estacion->ocupantes[i]->hp_base > 0) {
          aplicacion_de_danio(atacante, busqueda, estacion->ocupantes[i], 0);
        }
      }
    }
    else {
      for (int i = 0; i< estacion->contador; i++) {
        if (estacion->ocupantes[i]->bando_perteneciente != bando_aliado && estacion->ocupantes[i]->hp_base > 0 &&
            estacion->ocupantes[i]->escudos_tope->tope != NULL && estacion->ocupantes[i]->escudos_tope->tope->nombre_escudo == "Proyector de Campo Deflector") {
          aplicacion_de_danio(atacante, busqueda, estacion->ocupantes[i], 0);
          break;
        }
      }
    }
    busqueda->municion = busqueda->municion - gasto_de_municion(busqueda->costo_uso); //gasto encarecido por el costo_uso
  }
  if (busqueda->municion <= 0) {
    pop_cola_municiones(atacante);
  }
}

void plasma_pesado(Operativo *atacante, Operativo *recibiente) {
  if (atacante->municiones_tope->frente == NULL || atacante->municiones_tope->frente->nombre_arma != "Cañón de Plasma Pesado") return;
  //Esta es el arma mas simple del juego. Simplemente inflige el dano, no tiene ninguna habilidad o cualidad
  NodoMunicion *arma = atacante->municiones_tope->frente;
  aplicacion_de_danio(atacante, arma, recibiente, 0);
  arma->municion = arma->municion - gasto_de_municion(arma->costo_uso); //el costo_uso del arma encarece el disparo
  if (arma->municion <= 0) {
    pop_cola_municiones(atacante); // el arma agotada sale de la cola del atacante (no del recibiente)
  }
}

void francotirador_gauss(Operativo *atacante, Operativo *recibiente) {
  //Esta es una arma de tipo "Precision". Se me ocurre que inflinja un porcentaje adicional del 10 porciento del dano
  //debido a la alta precision del arma
  if (atacante->municiones_tope->frente == NULL || atacante->municiones_tope->frente->nombre_arma != "Rifle Francotirador Gauss") return;
  NodoMunicion *arma = atacante->municiones_tope->frente;
  //10% del ataque real (dano del arma + ataque del operativo), no solo del arma: asi el 10% es de verdad un 10%
  int danio_extra = (int)((arma->daño + atacante->ataque) * 0.10);
  aplicacion_de_danio(atacante, arma, recibiente, danio_extra);
  arma->municion = arma->municion - gasto_de_municion(arma->costo_uso); //gasto segun costo_uso
  if (arma->municion <= 0) {
    pop_cola_municiones(atacante); // sale del atacante
  }
}

void espada_de_iones(Operativo *atacante, Operativo *recibiente) {
  //Cuerpo a cuerpo. Teniendo en cuenta mi definicion de escudos, se me ocurre que haga un 20% mas de danio a los escudos personales (que son como los mas "fisicos")
  if (atacante->municiones_tope->frente == NULL || atacante->municiones_tope->frente->nombre_arma != "Espada de Iones") return;

  NodoMunicion *arma = atacante->municiones_tope->frente;

  if (recibiente->escudos_tope->tope != NULL) {
    if (recibiente->escudos_tope->tope->nombre_escudo == "Barrera de Energía Cinética") {
      //Se hace un 20% mas de danio, sobre el ataque real (arma + ataque del operativo), no solo el arma
      int danio_extra = (int)((arma->daño + atacante->ataque) * 0.20);
      aplicacion_de_danio(atacante, arma, recibiente, danio_extra);
      arma->municion = arma->municion - gasto_de_municion(arma->costo_uso); 
      if (arma->municion <= 0) {
        pop_cola_municiones(atacante);
      }
      return;
    }
  }
  //De lo contrario, danio comun
  aplicacion_de_danio(atacante, arma, recibiente, 0);
  arma->municion = arma->municion - gasto_de_municion(arma->costo_uso); 
  if (arma->municion <= 0) {
    pop_cola_municiones(atacante);
  }
}

void inyector_de_malware(Operativo *atacante, Operativo *recibiente) {
  if (atacante->municiones_tope->frente == NULL || atacante->municiones_tope->frente->nombre_arma != "Inyector de Malware") return;
  //La mecanica de este sera una especie de inyeccion de malware que modificara algun atributo del recibiente
  //Me gusta la idea de que le reste rapidez. Es el atributo mas comodamente modificable
  //Hare -20 de rapidez, ya que el personaje con menos rapidez es el Golem con 20, evitando asi rapideces negativas (no se si tienen algun riesgo, pero no
  //quiero comportamiento indefinido)
  NodoMunicion *arma = atacante->municiones_tope->frente;
  aplicacion_de_danio(atacante, arma, recibiente, 0);
  recibiente->rapidez = recibiente->rapidez - 20;
  if (recibiente->rapidez < 0) recibiente->rapidez = 0; // evita rapidez negativa tras varios golpes
  arma->municion = arma->municion - gasto_de_municion(arma->costo_uso); //gasto segun costo_uso
  if (arma->municion <= 0) {
    pop_cola_municiones(atacante);
  }
}

//estampa un operativo desde una plantilla de cualquier pool
//   pool: 1 = especie, 2 = personaje, 3 = heroe (solo el 3 marca es_heroe)
//   id_elegido / bando / clase los decide el jugador en la inyeccion interactiva
//el constructor colapsa el xor (fortaleza/danio) en 'ataque' y usa salud como hp_base
Operativo *crear_desde_plantilla(const PersonajePlantilla &p, int pool, int id_elegido, //recibe la plantilla elegida y simplemente estampa
                                 int bando, int clase) {
  Operativo *op = new Operativo(id_elegido, p.nombre, bando, p.salud, clase,
                                p.fortaleza, p.danio, p.rapidez, (pool == 3));
  //dotacion de escudos/armas por hash del id
  if (listaArmasGlobal != NULL && totalArmas > 0 && catalogoEscudos != NULL && cantEscudos > 0) {
    if (pool == 3) {
      //heroe: solo escudo del .txt por hash; su arsenal es exclusivamente troyano + disrupcion
      //(se encolan en aplicar_habilidades_de_heroe), asi sus habilidades especiales quedan
      //disponibles de una y no enterradas detras de un arma de catalogo
      equipar_escudo_desde_catalogo(op, id_elegido);
    } else {
      //especie / personaje: arma + escudo del .txt por hash
      equipar_operativo_desde_catalogo(op, id_elegido);
    }
  } else {
    insertar_escudos_en_pila(op);   //respaldo si los catalogos no cargaron
    insertar_municiones_en_cola(op);
  }
  return op;
}

// Stat de combate de la plantilla (colapso xor fortaleza/danio)
int ataque_plantilla(const PersonajePlantilla &p) {
  return (p.fortaleza > 0) ? p.fortaleza : p.danio;
}

// Imprime un pool numerado a partir de 'desde' (numero de la 1ra fila)
void imprimir_pool(const char *titulo, PersonajePlantilla *pool, int total, int desde) {
  cout << "-- " << titulo << " --" << endl;
  for (int i = 0; i < total; i++) {
    cout << " [" << (desde + i) << "] " << pool[i].nombre
         << " | Ataque "  << ataque_plantilla(pool[i])
         << " | Salud "   << pool[i].salud
         << " | Rapidez " << pool[i].rapidez << endl;
  }
}

//muestra solo los pools habilitados (segun la fase del turno) numerados de corrido y devuelve true
//con pool_elegido (1/2/3) + indice_elegido, asi un turno de heroe solo
//ofrece heroes, y los turnos normales nunca ofrecen heroes
bool elegir_plantilla(bool incersion_especies, bool incersion_personajes, bool incersion_heroes,
                      int &pool_elegido, int &indice_elegido) { //recibe los pools e indices por referencia y los modifica en memoria
  // aca armamos un menu corrido para que el jugador elija sin saber de pools internos
  // dependiendo de la fase y si es turno de heroe mostramos solo lo permitido
  // fronteras de la numeracion corrida (0 ancho para los pools no incluidos)
  int fin_esp = incersion_especies   ? totalEspecies   : 0;
  int fin_per = fin_esp + (incersion_personajes ? totalPersonajes : 0);
  int fin_her = fin_per + (incersion_heroes     ? totalHeroes     : 0);

  cout << "==========================================" << endl;
  cout << "          CATALOGO DE PLANTILLAS" << endl;
  cout << "==========================================" << endl;
  if (incersion_especies)   imprimir_pool("ESPECIES (tropa base)", catalogoEspecies, totalEspecies, 1);
  if (incersion_personajes) imprimir_pool("PERSONAJES (elite)",    catalogoPersonajes, totalPersonajes, fin_esp + 1);
  if (incersion_heroes)     imprimir_pool("HEROES (unicos)",       catalogoHeroes,     totalHeroes,     fin_per + 1);

  int opcion = 0;
  cout << ">> Elija plantilla a estampar: ";
  blindaje_entrada(opcion);

  if (incersion_especies && opcion >= 1 && opcion <= fin_esp) { //guards para asegurar que la eleccion cayo dentro de los opciones mostradas
    pool_elegido = 1; indice_elegido = opcion - 1;            return true;
  } else if (incersion_personajes && opcion > fin_esp && opcion <= fin_per) {
    pool_elegido = 2; indice_elegido = opcion - fin_esp - 1;  return true;
  } else if (incersion_heroes && opcion > fin_per && opcion <= fin_her) {
    pool_elegido = 3; indice_elegido = opcion - fin_per - 1;  return true;
  }
  cout << "[!] Opcion fuera de rango." << endl;
  return false;
}

// el heroe trae sus dos habilidades como unico arsenal (un solo uso cada una): troyano y disrupcion en ese orden
// no le ponemos arma de catalogo, asi la cola queda [TROYANO, DISRUPCION] y se disparan de una
// no tienen durabilidad de verdad, combate() las popea cuando las usa. danio 0 porque no pegan hp directo
// (troyano cambia bando, disrupcion reubica)
void dar_habilidades_de_heroe(Operativo *op) {
  const char *blasts[2] = {"TROYANO", "DISRUPCION"};
  for (int i = 0; i < 2; i++) {
    NodoMunicion *heroe = new NodoMunicion();
    heroe->tipo_blast   = blasts[i];
    heroe->nombre_arma  = blasts[i];
    heroe->daño         = 0;
    heroe->municion     = 50;
    heroe->costo_uso    = 0;
    bool identificador_valido = false;
    int identificador_nuevo;
    while (!identificador_valido) {
      identificador_nuevo = rand() % 9000 + 1000;
      bool resultado = el_id_en_equipo_serepite(identificador_nuevo, op, "arma");
      if (!resultado) identificador_valido = true;
      else continue;
    }
    heroe->identificador_municion = identificador_nuevo;
    heroe->sig_municion = NULL;
    push_cola_municiones(op, heroe);
  }
}

//asigna solo la clase  por rango de id, sin tocar stats ni equipo
//lo usa el modo predefinido (clase rapida) para derivar la clase a partir del id ya generado
void clasificar_por_id(Operativo *op) {
  int id = op->id_numerico;
  if (id < 500)      { op->clase_tipo = 3; op->nombre_clase += " [Hacker]"; }
  else if (id < 800) { op->clase_tipo = 2; op->nombre_clase += " [Ejecutor]"; }
  else               { op->clase_tipo = 1; op->nombre_clase += " [Juggernaut]"; }
}

//comun a todos los modos: si es heroe le encola sus habilidades de firma (troyano + disrupcion)
//la rapidez ya no da vida extra, ahora solo pesa como iniciativa en el combate (quien dispara primero)
void aplicar_habilidades_de_heroe(Operativo *op) {
  //un heroe suma troyano + disrupcion ademas de su arma (las habilidades no vienen en el .txt)
  if (op->es_heroe) dar_habilidades_de_heroe(op);
}

// predefinido para el modo clase rapida (modo 2)
// le pone clase y stats segun el rango del id, escudos simples por clase + un blast simple
// nada de archivos aca
// los otros modos no usan esto: catalogo deja todo como venia, personalizado deja lo que puso el jugador
// hacker: 60hp 10atk | ejecutor 100hp 30atk | juggernaut 150hp 15atk
void clasificar_y_equipar_por_id(Operativo *op) {
  clasificar_por_id(op);
  if (op->clase_tipo == 3)      { op->hp_base = 60;  op->salud = 60;  op->ataque = 10; }
  else if (op->clase_tipo == 2) { op->hp_base = 100; op->salud = 100; op->ataque = 30; }
  else                          { op->hp_base = 150; op->salud = 150; op->ataque = 15; }
  // Vaciar armas/escudos previos y dotar el set predefinido segun clase
  while (op->escudos_tope->tope != NULL)    pop_pila_escudos(op);
  while (!cola_municiones_esta_vacia(op))   pop_cola_municiones(op);
  insertar_escudos_en_pila(op);
  insertar_municiones_en_cola(op);
  aplicar_habilidades_de_heroe(op);
}

// Genera un ID aleatorio dentro del rango de la clase elegida,
// evitando duplicados ya presentes en el arbol.
int generar_id_por_clase(int clase) {
  int low, high;
  if      (clase == 3) { low = 1;   high = 499; }  // Hacker
  else if (clase == 2) { low = 500; high = 799; }  // Ejecutor
  else                 { low = 800; high = 999; }  // Juggernaut
  // tratamos de generar un id libre en el rango de la clase
  // si despues de 300 intentos no encontramos, devolvemos igual (el caller chequea)
  int id, intentos = 0;
  do {
    id = low + rand() % (high - low + 1);
    intentos++;
  } while (busqueda_de_operativo(id) != NULL && intentos < 300);
  return id;
}

void listar_armas_catalogo() {
  cout << "  -- Armas del catalogo (armas.txt) --" << endl;
  for (int i = 0; i < totalArmas; i++) {
    cout << "   [" << (i + 1) << "] " << listaArmasGlobal[i].nombre
         << " (" << listaArmasGlobal[i].tipo << ")  Dano " << listaArmasGlobal[i].danio
         << " | Muni " << listaArmasGlobal[i].muni << endl;
  }
}

void listar_escudos_catalogo() {
  cout << "  -- Escudos del catalogo (escudos.txt) --" << endl;
  for (int i = 0; i < cantEscudos; i++) {
    cout << "   [" << (i + 1) << "] " << catalogoEscudos[i].nombre
         << " (" << catalogoEscudos[i].tipo << ")  Absorcion " << catalogoEscudos[i].absorcion
         << " | Durabilidad " << catalogoEscudos[i].durabilidad << endl;
  }
}

//de aqui para abajo son asignaciones triviales segun el indice del catalogo (aburridoo)

void equipar_arma_por_indice(Operativo *op, int idx) {
  NodoMunicion *nueva = new NodoMunicion;
  nueva->identificador_municion = listaArmasGlobal[idx].id;
  nueva->nombre_arma = listaArmasGlobal[idx].nombre;
  nueva->tipo_blast  = listaArmasGlobal[idx].tipo;
  nueva->daño        = listaArmasGlobal[idx].danio;
  nueva->municion    = listaArmasGlobal[idx].muni;
  nueva->costo_uso   = listaArmasGlobal[idx].costo;
  nueva->sig_municion = NULL;
  push_cola_municiones(op, nueva);
}

void equipar_escudo_por_indice(Operativo *op, int idx) {
  NodoEscudo *nuevo = new NodoEscudo;
  nuevo->identificador_escudo = catalogoEscudos[idx].id;
  nuevo->nombre_escudo = catalogoEscudos[idx].nombre;
  nuevo->tipo_escudo   = catalogoEscudos[idx].tipo;
  nuevo->absorcion     = catalogoEscudos[idx].absorcion;
  nuevo->durabilidad   = catalogoEscudos[idx].durabilidad;
  nuevo->peso          = catalogoEscudos[idx].peso;
  push_pila_escudos(op, nuevo);
}

void equipar_arma_por_input(Operativo *op) {
  NodoMunicion *nueva = new NodoMunicion;
  cout << "   >> Nombre del arma: ";                       blindaje_texto(nueva->nombre_arma);
  cout << "   >> Tipo (ej. LASER / Fuego_Directo): ";      blindaje_texto(nueva->tipo_blast);
  cout << "   >> Dano: ";                                  blindaje_entrada(nueva->daño);
  while (nueva->daño > tope_razonable || nueva->daño < -tope_razonable) {
    cout << "[!] Fuera del tope razonable (+-" << tope_razonable << "). Intente de nuevo >> ";
    blindaje_entrada(nueva->daño);
  }
  cout << "   >> Municion: ";                              blindaje_entrada(nueva->municion);
  cout << "   >> Costo de uso: ";                          blindaje_entrada(nueva->costo_uso);
  bool identificador_valido = false;
  int identificador_nuevo;
  while (!identificador_valido) {
    identificador_nuevo = rand() % 9000 + 1000;
    bool resultado = el_id_en_equipo_serepite(identificador_nuevo, op, "arma");
    if (!resultado) identificador_valido = true;
    else continue;
  }
  nueva->identificador_municion = identificador_nuevo;
  nueva->sig_municion = NULL;
  push_cola_municiones(op, nueva);
}

void equipar_escudo_por_input(Operativo *op) {
  NodoEscudo *nuevo = new NodoEscudo;
  cout << "   >> Nombre del escudo: ";                     blindaje_texto(nuevo->nombre_escudo);
  cout << "   >> Tipo (ej. Escudo_Personal): ";            blindaje_texto(nuevo->tipo_escudo);
  cout << "   >> Absorcion: ";                             blindaje_entrada(nuevo->absorcion);
  while (nuevo->absorcion > tope_razonable || nuevo->absorcion < -tope_razonable) {
    cout << "[!] Fuera del tope razonable (+-" << tope_razonable << "). Intente de nuevo >> ";
    blindaje_entrada(nuevo->absorcion);
  }
  cout << "   >> Durabilidad: ";                           blindaje_entrada(nuevo->durabilidad);
  cout << "   >> Peso / costo de uso: ";                   blindaje_entrada(nuevo->peso);
  bool identificador_valido = false;
  int identificador_nuevo;
  while (!identificador_valido) {
    identificador_nuevo = rand() % 9000 + 1000;
    bool resultado = el_id_en_equipo_serepite(identificador_nuevo, op, "escudo");
    if (!resultado) identificador_valido = true;
    else continue;
  }
  nuevo->identificador_escudo = identificador_nuevo;
  nuevo->siguiente_escudo = NULL;
  push_pila_escudos(op, nuevo);
}

//estas dos son los de personalizados (el crud)

void elegir_arma_personalizada(Operativo *op) {
  cout << "  Arma del operativo (1 unica):" << endl;
  cout << "   1. Elegir del catalogo (armas.txt)" << endl;
  cout << "   2. Crearla por input" << endl;
  cout << "  >> Opcion: ";
  int modo_arma = 0; blindaje_entrada(modo_arma);
  if (modo_arma == 1 && listaArmasGlobal != NULL && totalArmas > 0) {
    int seleccion = 0;
    do {
      listar_armas_catalogo();
      cout << "  >> Numero de arma (1-" << totalArmas << "): ";
      blindaje_entrada(seleccion);
      if (seleccion < 1 || seleccion > totalArmas) cout << "[!] Fuera de rango, intente de nuevo." << endl; //guiard de rango
    } while (seleccion < 1 || seleccion > totalArmas);
    equipar_arma_por_indice(op, seleccion - 1);
  } else {
    if (modo_arma == 1) cout << "[!] Catalogo de armas no disponible; se creara por input." << endl;
    equipar_arma_por_input(op);
  }
}

void elegir_escudo_personalizado(Operativo *op) {
  cout << "  Escudo del operativo (1 unico):" << endl;
  cout << "   1. Elegir del catalogo (escudos.txt)" << endl;
  cout << "   2. Crearlo por input" << endl;
  cout << "  >> Opcion: ";
  int modo_escudo = 0; blindaje_entrada(modo_escudo);
  if (modo_escudo == 1 && catalogoEscudos != NULL && cantEscudos > 0) {
    int seleccion = 0;
    do {
      listar_escudos_catalogo();
      cout << "  >> Numero de escudo (1-" << cantEscudos << "): ";
      blindaje_entrada(seleccion);
      if (seleccion < 1 || seleccion > cantEscudos) cout << "[!] Fuera de rango, intente de nuevo." << endl;
    } while (seleccion < 1 || seleccion > cantEscudos);
    equipar_escudo_por_indice(op, seleccion - 1);
  } else {
    if (modo_escudo == 1) cout << "[!] Catalogo de escudos no disponible; se creara por input." << endl;
    equipar_escudo_por_input(op);
  }
}

// el bando lo decide el coin flip
// si es turno de heroe: no hay personalizacion y el catalogo solo te da heroes
// fase (solo en turnos normales): 1=solo especies, 2=especies+personajes (nunca heroes)
//
// hay 3 formas de crear operativos, cada una va por su lado sin meterse con las otras:
// 1. catalogo: tomas una plantilla del txt y le pones escudo+arma del txt (por hash del id), los stats quedan como venian en la plantilla
// 2. clase rapida: le das clase (juggernaut/ejecutor/hacker) y le pones stats fijos + escudo simple + un blast simple (LASER/EMP/RACIMO), no toca los archivos
// 3. personalizado: tu pones nombre, hp, rapidez y ataque a mano (esos stats son soberanos, nadie los toca) + escudo y arma del txt por hash del id
//
// aparte: cuando es turno de heroe solo estampas de heroes.txt y solo le pones el escudo del txt por hash; el arsenal son solo troyano + disrupcion (no arma de catalogo)
// asi las habilidades especiales se disparan de una
Operativo *creacion_de_personaje(int bando = 1, bool turno_heroe = false, int fase = 2) {
  // aca se decide como nace el operativo
  // dependiendo si es turno de heroe o no, y en que fase vamos (1 o 2)
  // el modo 1 usa los txt, el 2 es rapido por clase, el 3 es todo a mano

  int modo = 1; // por defecto: catalogo
  if (turno_heroe) {
    cout << "[INFO] Turno de heroe: se copia del catalogo de heroes (sin personalizacion)" << endl;
  } else {
    cout << "[CREAR] Como desea crear el operativo?" << endl;
    cout << "   1. Catalogo de plantillas (especie / personaje / heroe)" << endl;
    cout << "   2. Clase predefinida rapida (Hacker / Ejecutor / Juggernaut)" << endl;
    cout << "   3. Operativo 100porciento personalizado" << endl;
    cout << ">> Opcion: ";
    blindaje_entrada(modo);
  }

  //Modo 2
  if (modo == 2 && !turno_heroe) {
    int clase = 0;
    cout << "  Clase: 1.Juggernaut (ID 800-999)  2.Ejecutor (ID 500-799)  3.Hacker (ID 1-499)" << endl;
    cout << "  >> Clase: ";
    blindaje_entrada(clase);
    if (clase < 1 || clase > 3) { cout << "[!] Clase invalida." << endl; return NULL; }

    int id = generar_id_por_clase(clase);
    if (busqueda_de_operativo(id) != NULL) {
      cout << "[!] No se pudo generar un ID libre en ese rango." << endl;
      return NULL;
    }

    // Nombres genericos por clase
    string nombres[3][4] = {
      {"Titan-Alpha", "Titan-Beta", "Titan-Gamma", "Titan-Delta"},      // Juggernaut (clase 1)
      {"Blade-01", "Blade-02", "Blade-03", "Blade-04"},                 // Ejecutor   (clase 2)
      {"Ghost-X", "Ghost-Y", "Ghost-Z", "Ghost-W"}                      // Hacker     (clase 3)
    };
    string nombre = nombres[clase - 1][rand() % 4];

    // Atributos base segun clase (se sobreescriben en clasificar_y_equipar_por_id)
    int hp_inicial   = (clase == 1) ? 150 : (clase == 2) ? 100 : 60;
    int atke_inicial   = (clase == 1) ? 15  : (clase == 2) ? 30  : 10;
    int rapid_inicial = (clase == 1) ? 30  : (clase == 2) ? 50  : 70;

    int fortaleza = (bando == 1) ? atke_inicial : 0;
    int lesion = (bando == 2) ? atke_inicial : 0;

    Operativo *nuevo = new Operativo(id, nombre, bando, hp_inicial, clase, fortaleza, lesion, rapid_inicial, false);
    clasificar_y_equipar_por_id(nuevo);
    ordenacion_en_arbol(nuevo);
    cout << "[+] Clase rapida [ID " << id << "] " << nuevo->nombre_clase
         << " | HP " << nuevo->hp_base << " | Ataque " << nuevo->ataque << endl;
    return nuevo;
  }

  //Modo 3
  if (modo == 3 && !turno_heroe) {
    int id = 0;
    do {
      cout << "  >> Ingrese ID Numerico (1-999): ";
      blindaje_entrada(id);
      if (id < 1 || id > 999) {
        cout << "[!] ID fuera de rango. Debe estar entre 1 y 999." << endl;
        id = 0; // forzar otra iteracion
      } else if (busqueda_de_operativo(id) != NULL) {
        cout << "[!] ID " << id << " ya esta en uso. Insercion perdida." << endl;
        return NULL;
      }
    } while (id == 0);

    string nombre;
    int hp = 0, rapidez = 0, ataque = 0;
    cout << "  >> Nombre del operativo: ";
    blindaje_texto(nombre);
    cout << "  >> Salud BASE: ";
    blindaje_entrada(hp);
    while (hp > tope_razonable || hp < -tope_razonable) {
      cout << "[!] Fuera del tope razonable (+-" << tope_razonable << "). Intente de nuevo >> ";
      blindaje_entrada(hp);
    }
    cout << "  >> Rapidez: ";
    blindaje_entrada(rapidez);
    while (rapidez > tope_razonable || rapidez < -tope_razonable) {
      cout << "[!] Fuera del tope razonable (+-" << tope_razonable << "). Intente de nuevo >> ";
      blindaje_entrada(rapidez);
    }
    cout << "  >> Ataque base: ";
    blindaje_entrada(ataque);
    while (ataque > tope_razonable || ataque < -tope_razonable) {
      cout << "[!] Fuera del tope razonable (+-" << tope_razonable << "). Intente de nuevo >> ";
      blindaje_entrada(ataque);
    }

    int fortaleza = (bando == 1) ? ataque : 0;
    int lesion = (bando == 2) ? ataque : 0;

    Operativo *nuevo = new Operativo(id, nombre, bando, hp, 0, fortaleza, lesion, rapidez, false);
    //personalizado: las stats que ingresa el jugador (HP, rapidez, ataque) son soberanas, no las pisa
    //ninguna otra modalidad.
    elegir_arma_personalizada(nuevo); //elecciones de personalizacion en armas y escudos
    elegir_escudo_personalizado(nuevo);
    aplicar_habilidades_de_heroe(nuevo); //personalizado no es heroe, asi que esto no le encola nada
    ordenacion_en_arbol(nuevo);
    cout << "[+] Personalizado [ID " << id << "] " << nuevo->nombre_clase
         << " | stats por input | HP " << nuevo->hp_base << " | Ataque " << nuevo->ataque << endl;
    return nuevo;
  }

  //Modo 1 (catalogo)
  int id = 0;
  do {
    // el id es la clave del arbol B4, asi que tiene que ser unico y entre 1-999
    // si ya existe se pierde la insercion (el dado "gasta" la bala)
    cout << "  >> Ingrese ID Numerico (1-999): ";
    blindaje_entrada(id);
    if (id < 1 || id > 999) {
      cout << "[!] ID fuera de rango. Debe estar entre 1 y 999." << endl;
      id = 0;
    } else if (busqueda_de_operativo(id) != NULL) {
      cout << "[!] ID " << id << " ya esta en uso. Insercion perdida." << endl; 
      return NULL;
    }
  } while (id == 0);

  //pools elegibles segun el turno: turno de heroe = solo heroes. turno normal = especies y
  //(desde fase 2) personajes, nunca heroes, asi no se cuela un heroe fuera de su turno ni al reves
  bool incercion_especies = !turno_heroe;
  bool incersion_personaje = !turno_heroe && fase >= 2;
  bool incersion_heroes =  turno_heroe;

  int pool = 0, indice = 0;
  if (!elegir_plantilla(incercion_especies, incersion_personaje, incersion_heroes, pool, indice)) return NULL;

  PersonajePlantilla *catalogo = (pool == 1) ? catalogoEspecies
                          : (pool == 2) ? catalogoPersonajes
                                        : catalogoHeroes;

  Operativo *nuevo = crear_desde_plantilla(catalogo[indice], pool, id, bando, 0);
  // en modo catalogo: estampamos la plantilla tal cual del txt (stats + equipo por hash del id)
  // solo le aplicamos la evasion por rapidez y si es heroe le metemos troyano+disrupcion
  // no le derivamos clase por id ni le reequipamos, el catalogo ya trae todo listo
  aplicar_habilidades_de_heroe(nuevo);
  ordenacion_en_arbol(nuevo);
  cout << "[+] Catalogo [ID " << id << "] " << nuevo->nombre_clase
       << " | HP " << nuevo->hp_base << " | Ataque " << nuevo->ataque << endl;
  return nuevo;
}

NodoEscudo *pop_simple_pila(Operativo *operativo_recibido) { // Primitiva
  // Esta funcion simplemente extrae el nodo del tope de la PILA y devuelve su
  // referencia Este procedimiento es escencial ya que se repite en todas las
  // manipulaciones posteriores de la pila
  if (operativo_recibido->escudos_tope->tope == NULL) {
    return NULL;
  }

  NodoEscudo *actual = operativo_recibido->escudos_tope->tope;
  operativo_recibido->escudos_tope->tope = actual->siguiente_escudo;

  actual->siguiente_escudo = NULL;

  return actual;
}

NodoMunicion *pop_simple_cola(Operativo *operativo_recibido) { // Primitiva
  // Notarq como esta funcion solo saca el nodo del frente y devuelve su
  // referencia, es un simple POP Al igual que el de la pila, es un algoritmo
  // escencial
  if (operativo_recibido->municiones_tope->frente == NULL) {
    return NULL;
  }
  // Apuntamos al primero de la fila (frente de la cola)
  NodoMunicion *actual = operativo_recibido->municiones_tope->frente;
  operativo_recibido->municiones_tope->frente = actual->sig_municion;

  // Si despues de mover el frente de la cola queda vacia, el final es null
  if (operativo_recibido->municiones_tope->frente == NULL) {
    operativo_recibido->municiones_tope->final = NULL;
  }

  actual->sig_municion = NULL;

  return actual;
}

NodoEscudo *procedimiento_busqueda_escudo(Operativo *operativo_recibido,
                                          int escudo_modificar) {
  // esta funcion busca y devuelve la referencia del escudo que queremos
  // sigue LIFO de pila, vamos sacando hasta encontrar el que coincide
  // aca si conviene hacer break cuando lo encontramos porque en pila el orden no se altera tanto al volver a meter
  // usamos una pila auxiliar pa no perder el resto
  if (operativo_recibido == NULL ||
      operativo_recibido->escudos_tope->tope == NULL) {
    return NULL;
  }

  PilaDefensa temporal; // Pila auxiliar para no perder los datos de busqueda
  temporal.tope = NULL;

  NodoEscudo *nodo_encontrado = NULL;
  NodoEscudo *actual = NULL;

  // Proceso de vaciar la pila desde el principio LIFO para buscar el dato
  while (operativo_recibido->escudos_tope->tope != NULL) {

    actual = operativo_recibido->escudos_tope->tope;
    operativo_recibido->escudos_tope->tope = actual->siguiente_escudo;

    actual->siguiente_escudo =
        temporal.tope; // Proceso de entrada a la pila auxiliar
    temporal.tope = actual;

    // Si coincide el ID, guardo la dirrecion de memoria en mi variable de
    // retorno
    if (actual->identificador_escudo == escudo_modificar) {
      nodo_encontrado = actual;
    }
  }

  while (temporal.tope !=
         NULL) { // REINTEGRACION de los nodos a la pila original

    NodoEscudo *nodo_restaurar = temporal.tope;
    temporal.tope = temporal.tope->siguiente_escudo;

    nodo_restaurar->siguiente_escudo = operativo_recibido->escudos_tope->tope;
    operativo_recibido->escudos_tope->tope = nodo_restaurar;
  }

  return nodo_encontrado;
}

NodoMunicion *procedimiento_busqueda_municion(Operativo *operativo_recibido,
                                              int municion_modificar) {

  // busca una municion especifica y devuelve su referencia en memoria
  // importante: no la desconectamos, solo la modificamos donde esta
  // como es COLA hay que vaciarla TODA a una auxiliar, no podemos hacer break a la mitad
  // si cortamos a la mitad se nos voltea el orden (a diferencia de la pila)
  if (operativo_recibido == NULL ||
      operativo_recibido->municiones_tope->frente == NULL) {
    return NULL;
  }

  ColaArsenal cola_temporal; // SE usa estructura auxiliar
  cola_temporal.frente = NULL;
  cola_temporal.final = NULL;

  NodoMunicion *municion_recuperar = NULL;

  // Recorro la cola sacando por el frente
  while (operativo_recibido->municiones_tope->frente != NULL) {

    NodoMunicion *actual = operativo_recibido->municiones_tope->frente;
    operativo_recibido->municiones_tope->frente = actual->sig_municion;

    if (operativo_recibido->municiones_tope->frente == NULL) {
      operativo_recibido->municiones_tope->final = NULL;
    }

    // Si es la municion solicitada, guardo el puntero
    if (actual->identificador_municion == municion_modificar) {
      municion_recuperar = actual;
    }

    // Aqui se mete el nodo en la cola temporal para no danar el orden
    actual->sig_municion = NULL;
    if (cola_temporal.frente == NULL) {
      cola_temporal.frente = actual;
      cola_temporal.final = actual;
    } else {
      cola_temporal.final->sig_municion = actual;
      cola_temporal.final = actual;
    }
  }

  while (cola_temporal.frente != NULL) { // REINTEGRACION A LA COLA ORIGINAL

    NodoMunicion *actual = cola_temporal.frente;
    cola_temporal.frente = actual->sig_municion;

    if (cola_temporal.frente == NULL) {
      cola_temporal.final = NULL;
    }

    actual->sig_municion = NULL;
    // Se usa la logica del push al final para que queden en el mismo orden
    // original
    if (operativo_recibido->municiones_tope->frente == NULL) {
      operativo_recibido->municiones_tope->frente = actual;
      operativo_recibido->municiones_tope->final = actual;
    } else {
      operativo_recibido->municiones_tope->final->sig_municion = actual;
      operativo_recibido->municiones_tope->final = actual;
    }
  }

  return municion_recuperar;
}

void mostrar_pila_escudos(Operativo *operativo_recibido) { // Mostrado de la
                                                           // pila
  if (operativo_recibido == NULL ||
      operativo_recibido->escudos_tope->tope == NULL) {
    cout << "[*] Operativo sin escudos activos." << endl;
    return;
  }
  // Puntero auxiliar para recorrer la pila sin destruirla
  NodoEscudo *actual_escudo = operativo_recibido->escudos_tope->tope;
  cout << "[PILA DE ESCUDOS] (operativo ID " << operativo_recibido->id_numerico << ")" << endl;
  while (actual_escudo != NULL) {
    cout << "  [ID " << actual_escudo->identificador_escudo << "] " << actual_escudo->nombre_escudo
         << " | Tipo: " << actual_escudo->tipo_escudo
         << " | Absorcion: " << actual_escudo->absorcion
         << " | Durabilidad: " << actual_escudo->durabilidad
         << " | Peso: " << actual_escudo->peso << endl;
    actual_escudo = actual_escudo->siguiente_escudo; // salto al siguiente nodo
  }
}

void mostrar_cola_municiones(
    Operativo *operativo_recibido) { // Mostrado de la cola (en su entero)
  if (operativo_recibido == NULL ||
      operativo_recibido->municiones_tope->frente == NULL) {
    cout << "[*] Arsenal vacio." << endl;
    return;
  }
  NodoMunicion *aux = operativo_recibido->municiones_tope->frente;
  cout << "[ARSENAL] (operativo ID " << operativo_recibido->id_numerico << ")" << endl;
  while (aux != NULL) {
    cout << "  [ID " << aux->identificador_municion << "] "
         << (aux->nombre_arma.empty() ? aux->tipo_blast : aux->nombre_arma)
         << " | Tipo: " << aux->tipo_blast
         << " | Daño: " << aux->daño
         << " | Municion: " << aux->municion
         << " | Costo: " << aux->costo_uso << endl;
    aux = aux->sig_municion;
  }
}

void Eliminar_pila_escudos(
    Operativo *operativo_recibido,
    int id_escudo) { // Eliminacion que sigue estrictamente principios de la
                     // estructura.

  bool encontrado = false;
  // verificacion de lista vacia
  if (pila_escudos_esta_vacia(operativo_recibido)) {
    cout << "[*] No se encuentran escudos actualmente." << endl;
    return;
  } else {
    PilaDefensa
        aux; // Pila auxiliar creada para eliminar nodos desde el principio LIFO
    aux.tope = NULL;

    while (operativo_recibido->escudos_tope->tope != NULL) {

      NodoEscudo *actual = pop_simple_pila(
          operativo_recibido); // se extraen uno por uno hasta llegar al deseado
      if (actual->identificador_escudo == id_escudo && !encontrado) {
        delete actual; // Eliminacion del nodo encontrado para liberar memoria
        actual =
            NULL; // Puntero local apuntando a null para evitar apuntes a basura
        cout << "[+] Escudo [" << id_escudo << "] eliminado exitosamente."
             << endl;
        encontrado = true;
        break;
      } else {
        // Caso 1
        actual->siguiente_escudo =
            aux.tope; // si no es el escudo identificado, movemos el actual a la
                      // pila auxiliar
        aux.tope = actual;
      }
    }
    // Mover nodos de la pila auxiliar a la original
    while (aux.tope != NULL) {
      NodoEscudo *restaurar = aux.tope; // Puntero auxiliar apuntando a la
                                        // cabeza de la pila auxiliar
      aux.tope = restaurar->siguiente_escudo;

      // restauracion de nodos a la pila original de escudos
      restaurar->siguiente_escudo = operativo_recibido->escudos_tope->tope;
      operativo_recibido->escudos_tope->tope = restaurar;
    }
    // Aviso de que no se encontro el id del escudo
    if (encontrado == false) {
      cout << "[!] No se encontro el escudo con el identificador: " << id_escudo
           << endl;
    }
  }
}

void Eliminar_cola_municiones(
    Operativo *op,
    int id_municion) { // esta eliminacion se hace siguiendo estrictamente los
                       // principios de la estructura de cola . No se puede
                       // hacer por iteracionn simple
  // Chequeo de que el arsenal contenga armas y no este vacia
  if (cola_municiones_esta_vacia(op)) {
    cout << "[*] El arsenal esta vacio actualmente." << endl;
    return;
  }

  ColaArsenal cola_temporal; // Cola auxiliar para administrar los nodos que no
                             // deseamos eliminar
  cola_temporal.frente = NULL;
  cola_temporal.final = NULL;

  bool destruido = false;

  while (op->municiones_tope->frente != NULL) {
    NodoMunicion *actual =
        pop_simple_cola(op); // se va sacando uno por uno por frente (FIFO)

    if (actual->identificador_municion == id_municion &&
        !destruido) { // Eliminacion del Id encontrado
      delete actual;
      actual = NULL;
      destruido = true;
      cout << "[+] Arma [" << id_municion << "] purgada del arsenal." << endl;
    } else {
      if (cola_temporal.frente == NULL) {
        cola_temporal.frente = actual;
        cola_temporal.final = actual;
      } else {
        cola_temporal.final->sig_municion = actual;
        cola_temporal.final = actual;
      }
    }
  }

  // Regreso de los nodos transferidos de la cola auxiliar a la cola original
  // del arsenal
  while (cola_temporal.frente != NULL) {
    NodoMunicion *nodo_restaurar = cola_temporal.frente;
    cola_temporal.frente = cola_temporal.frente->sig_municion;

    if (cola_temporal.frente == NULL) {
      cola_temporal.final = NULL;
    }

    nodo_restaurar->sig_municion = NULL;
    push_cola_municiones(op, nodo_restaurar);
  }
  // Comprobacion de que si bool es falso, el id no se encuentra en la cola
  if (!destruido) {
    cout << "[!] Arma [" << id_municion << "] no localizada en el arsenal." << endl;
  }
}

//actualizador de la pila de escudos por input: se elige un escudo por su identificacion y se le
//cambia el dato que se quiera. sigue LIFO al buscar el nodo (procedimiento_busqueda_escudo)
void actualizar_pila_escudos(Operativo *operativo_recibido) {
  if (operativo_recibido == NULL) {
    cout << "[!] El operativo seleccionado no existe. Abortando directriz." << endl;
    return;
  }
  if (pila_escudos_esta_vacia(operativo_recibido)) {
    cout << "[*] La pila de escudos esta vacia. Nada que modificar." << endl;
    return;
  }

  cout << "[ACTUALIZACION DE ESCUDOS]" << endl;
  mostrar_pila_escudos(operativo_recibido);
  cout << ">> Identificacion del escudo a modificar: ";
  int escudo_a_modificar = 0;
  blindaje_entrada(escudo_a_modificar);

  NodoEscudo *actual = procedimiento_busqueda_escudo(operativo_recibido, escudo_a_modificar);
  if (actual == NULL) {
    cout << "[!] El escudo que desea modificar no existe en la pila de escudos." << endl;
    return;
  }

  int decision = 0;
  do {
    cout << "1. Cambiar absorcion" << endl;
    cout << "2. Cambiar durabilidad" << endl;
    cout << "3. Cambiar identificador" << endl;
    cout << "4. Cambiar nombre" << endl;
    cout << "5. Cambiar peso" << endl;
    cout << "6. Eliminar escudo" << endl;
    cout << "7. Salir" << endl;
    cout << ">> Su eleccion: ";
    blindaje_entrada(decision);

    switch (decision) {
      case 1: {
        cout << ">> Nueva absorcion: ";
        int absorcion; blindaje_entrada(absorcion);
        //la absorcion se le resta al ataque en combate, mismo tope para no desbordar el int
        if (absorcion > tope_razonable || absorcion < -tope_razonable) { cout << "[!] Fuera del tope razonable (+-" << tope_razonable << "). Valor no aplicado." << endl; break; }
        actual->absorcion = absorcion;
        cout << "[+] Absorcion de " << actual->nombre_escudo << " cambiada a " << absorcion << endl;
        break;
      }
      case 2: {
        cout << ">> Nueva durabilidad: ";
        int durabilidad; blindaje_entrada(durabilidad);
        actual->durabilidad = durabilidad;
        cout << "[+] Durabilidad de " << actual->nombre_escudo << " cambiada a " << durabilidad << endl;
        break;
      }
      case 3: {
        cout << ">> Nuevo identificador: ";
        int identificador_nuevo; blindaje_entrada(identificador_nuevo);
        bool esta_disponible = true;
        NodoEscudo *busqueda = operativo_recibido->escudos_tope->tope;
        while (busqueda) {
          if (busqueda->identificador_escudo == identificador_nuevo) {
            esta_disponible = false;
            break;
          }
          busqueda = busqueda->siguiente_escudo;
        }
        if (esta_disponible) {
          actual->identificador_escudo = identificador_nuevo;
          cout << "[+] Identificador cambiado a " << identificador_nuevo << endl;
        }
        else {
          cout << "[!] Identificador en uso. No ha sido posible asignarlo" << endl;
        }
        break;
      }
      case 4: {
        cout << ">> Nuevo nombre: ";
        string nom; blindaje_texto(nom);
        actual->nombre_escudo = nom;
        cout << "[+] Nombre del escudo cambiado a " << nom << endl;
        break;
      }
      case 5: {
        cout << ">> Nuevo peso: ";
        int peso; blindaje_entrada(peso);
        actual->peso = peso;
        cout << "[+] Peso de " << actual->nombre_escudo << " cambiado a " << peso << endl;
        break;
      }
      case 6: 
      {
        Eliminar_pila_escudos(operativo_recibido, actual->identificador_escudo);
        decision = 7;
        break;
      }
      default: cout << "[!] Opcion invalida." << endl;
    }
  } while (decision != 7);

  cout << "[RESUMEN] Escudos del operativo tras los cambios:" << endl;
  mostrar_pila_escudos(operativo_recibido);
}

//actualizador de la cola de municiones por input: se elige un arma por su identificacion y se le
//cambia el dato que se quiera. sigue FIFO al buscar el nodo (procedimiento_busqueda_municion)
void actualizar_cola_municiones(Operativo *operativo_recibido) {
  if (operativo_recibido == NULL) {
    cout << "[!] El operativo seleccionado no existe. Abortando directriz." << endl;
    return;
  }
  if (cola_municiones_esta_vacia(operativo_recibido)) {
    cout << "[*] El arsenal esta vacio. Nada que modificar." << endl;
    return;
  }

  cout << "[ACTUALIZACION DE ARMAS]" << endl;
  mostrar_cola_municiones(operativo_recibido);
  cout << ">> Identificacion del arma a modificar: ";
  int arma_a_modificar = 0;
  blindaje_entrada(arma_a_modificar);

  NodoMunicion *actual = procedimiento_busqueda_municion(operativo_recibido, arma_a_modificar);
  if (actual == NULL) {
    cout << "[!] El arma seleccionada no existe en el arsenal." << endl;
    return;
  }

  int decision = 0;
  do {
    cout << "1. Cambiar daño" << endl;
    cout << "2. Cambiar costo de uso" << endl;
    cout << "3. Cambiar identificador" << endl;
    cout << "4. Cambiar municion" << endl;
    cout << "5. Cambiar nombre" << endl;
    cout << "6. Eliminar arma" << endl;
    cout << "7. Salir" << endl;
    cout << ">> Su eleccion: ";
    blindaje_entrada(decision);

    switch (decision) {
      case 1: {
        cout << ">> Nuevo daño: ";
        int danio; blindaje_entrada(danio);
        //el daño del arma se suma al ataque del operativo en combate, asi que le pongo el mismo tope
        if (danio > tope_razonable || danio < -tope_razonable) { cout << "[!] Fuera del tope razonable (+-" << tope_razonable << "). Valor no aplicado." << endl; break; }
        actual->daño = danio;
        cout << "[+] Daño de " << actual->nombre_arma << " cambiado a " << danio << endl;
        break;
      }
      case 2: {
        cout << ">> Nuevo costo de uso: ";
        int costo_uso; blindaje_entrada(costo_uso);
        actual->costo_uso = costo_uso;
        cout << "[+] Costo de uso de " << actual->nombre_arma << " cambiado a " << costo_uso << endl;
        break;
      }
      case 3: {
        cout << ">> Nuevo identificador: ";
        int identificador_nuevo; blindaje_entrada(identificador_nuevo);
        bool esta_disponible = true;
        NodoMunicion *busqueda = operativo_recibido->municiones_tope->frente;
        while (busqueda) {
          if (busqueda->identificador_municion == identificador_nuevo) {
            esta_disponible = false;
            break;
          }
          busqueda = busqueda->sig_municion;
        }
        if (esta_disponible) {
          actual->identificador_municion = identificador_nuevo;
          cout << "[+] Identificador cambiado a " << identificador_nuevo << endl;
        }
        else {
          cout << "[!] Identificador en uso. No ha sido posible asignarlo" << endl;
        }
        break;
      }
      case 4: {
        cout << ">> Nueva municion: ";
        int municion; blindaje_entrada(municion);
        actual->municion = municion;
        cout << "[+] Municion de " << actual->nombre_arma << " cambiada a " << municion << endl;
        break;
      }
      case 5: {
        cout << ">> Nuevo nombre: ";
        string nom; blindaje_texto(nom);
        actual->nombre_arma = nom;
        cout << "[+] Nombre del arma cambiado a " << nom << endl;
        break;
      }
      case 6: {
        Eliminar_cola_municiones(operativo_recibido, actual->identificador_municion);
        decision = 7;
        break;
      }
      default: cout << "[!] Opcion invalida." << endl;
    }
  } while (decision != 7);

  cout << "[RESUMEN] Armas del operativo tras los cambios:" << endl;
  mostrar_cola_municiones(operativo_recibido);
}

void copiar_de_catalogo_en_modificar(Operativo *actual) {
  if (actual == NULL) return;
    int tipo_origen = 0;
    cout << endl << "[+] Operativo Detectado: " << actual->nombre_clase << " | HP: " << actual->hp_base << endl;
    cout << "--- SELECCIONE EL MOLDE DE TRANSFORMACION ---" << endl;
    cout << "1. Elegir ID desde el Catalogo de Personaje (Clases Base desde personajes.txt)" << endl;
    cout << "2. Elegir ID desde el Catalogo de Especies (Carga desde especie.txt)" << endl;
    cout << "3. Salir" << endl;
    
    do {
      cout << ">> Seleccione su directriz de origen (1, 2 o 3): ";
      blindaje_entrada(tipo_origen);
    } while (tipo_origen < 1 || tipo_origen > 3);

    int directriz_elegida = 0;

    //opcion 1
    if (tipo_origen == 1) {
      //catalogo vacio o no cargado: el rango de abajo quedaria 1-0 (imposible de cumplir) y el do-while
      //colgaria para siempre. Cortamos aca antes de que eso pase
      if (totalPersonajes <= 0 || catalogoPersonajes == nullptr) {
        cout << "[!] Catalogo de personajes vacio o no cargado. Cancelando la transformacion." << endl;
        return;
      }
      cout << "--- MOLDES DE PERSONAJES DISPONIBLES ---" << endl;
      for (int i = 0; i < totalPersonajes; i++) {
        cout << i + 1 << ". Nombre de Personaje: " << catalogoPersonajes[i].nombre
             << " (HP Base: " << catalogoPersonajes[i].salud << ")" << endl;
      }

      do {
        cout << ">> Elija el nuevo personaje (1-" << totalPersonajes << "): ";
        blindaje_entrada(directriz_elegida);
      } while (directriz_elegida < 1 || directriz_elegida > totalPersonajes);

      actual->nombre_clase = catalogoPersonajes[directriz_elegida - 1].nombre;
      actual->fortaleza = catalogoPersonajes[directriz_elegida - 1].fortaleza;
      actual->daño = catalogoPersonajes[directriz_elegida - 1].danio;
      actual->salud = catalogoPersonajes[directriz_elegida - 1].salud;
      actual->hp_base = catalogoPersonajes[directriz_elegida - 1].salud; // Actualizamos hp_base requerido por flujo
      actual->rapidez = catalogoPersonajes[directriz_elegida - 1].rapidez;
      //el XOR se recalcula con los datos del molde nuevo, sino el operativo se queda peleando con el
      //ataque viejo aunque ya cambio de nombre/HP/rapidez (el combate lee 'ataque',no fortaleza/danio)
      actual->ataque = (actual->fortaleza > 0) ? actual->fortaleza : actual->daño;
    }

    //opcion 2
    else if (tipo_origen == 2) {
      //mismo guard que en personajes: sin esto, catalogo vacio cuelga el do-while de abajo para siempre
      if (totalEspecies <= 0 || catalogoEspecies == nullptr) {
        cout << "[!] Catalogo de especies vacio o no cargado. Cancelando la transformacion." << endl;
        return;
      }
      cout << "--- MOLDES DE ESPECIES DISPONIBLES ---" << endl;
      for (int i = 0; i < totalEspecies; i++) {
        cout << i + 1 << ". Nombre de Especie: " << catalogoEspecies[i].nombre
             << " (HP Base: " << catalogoEspecies[i].salud << ")" << endl;
      }

      do {
        cout << ">> Elija la nueva especie (1-" << totalEspecies << "): ";
        blindaje_entrada(directriz_elegida);
      } while (directriz_elegida < 1 || directriz_elegida > totalEspecies);

      actual->nombre_clase = catalogoEspecies[directriz_elegida - 1].nombre;
      actual->fortaleza = catalogoEspecies[directriz_elegida - 1].fortaleza;
      actual->daño = catalogoEspecies[directriz_elegida - 1].danio;
      actual->salud = catalogoEspecies[directriz_elegida - 1].salud;
      actual->hp_base = catalogoEspecies[directriz_elegida - 1].salud;
      actual->rapidez = catalogoEspecies[directriz_elegida - 1].rapidez;
      //idem opcion 1: sin esto el ataque real de combate se queda con el valor viejo
      actual->ataque = (actual->fortaleza > 0) ? actual->fortaleza : actual->daño;
    }

    //opcion 3
    else return; 
}

//editor completo de un operativo por input: todos sus datos son actualizables a libertad del usuario
void modificar_operativo() {
  //En esta hemos decidido no validar stats (ni en ningun otro modificador por input) ya que en funcionalidades CRUD dejamos total libertad al usuario
  if (Arbol == NULL) {
    cout << "[*] No hay operativos desplegados en el arbol. Nada que modificar." << endl;
    return;
  }

  cout << "[MODIFICACION DE OPERATIVO]" << endl;
  int id = 0;
  Operativo *actual = NULL;
  while (actual == NULL) {
    mostrar_arbol();
    cout << ">> ID del operativo a modificar (0 para cancelar): ";
    blindaje_entrada(id);
    if (id == 0) { cout << "[*] Modificacion cancelada." << endl; return; } //salida por 0 para no quedar atrapado si se entro al modificador por error
    actual = buscar_en_arbol(Arbol, id);
    if (actual == NULL) cout << "[!] Operativo inexistente, intente de nuevo" << endl;
  }
  cout << ">> Modificando a " << actual->nombre_clase << " (ID " << actual->id_numerico << ")" << endl;

  int decision = 0;
  do {
    cout << "1. Cambiar ID" << endl;
    cout << "2. Cambiar bando" << endl;
    cout << "3. Cambiar nombre" << endl;
    cout << "4. Cambiar ataque" << endl;
    cout << "5. Cambiar HP" << endl;
    cout << "6. Cambiar rapidez" << endl;
    cout << "7. Cambiar estatus de heroe" << endl;
    cout << "8. Modificar escudos" << endl;
    cout << "9. Modificar armas" << endl;
    cout << "10. Eliminar operativo" << endl;
    cout << "11. Copiar operativo del catalogo (solo especies y personajes)" << endl;
    cout << "12. Salir" << endl;
    cout << ">> Su eleccion: ";
    blindaje_entrada(decision);

    switch (decision) {
      case 1: {
        cout << "[*] Cambiando el ID del operativo (" << actual->id_numerico << ")..." << endl;
        cout << ">> Nuevo ID (1-999, libre): ";
        int nuevo_id; blindaje_entrada(nuevo_id);
        if (nuevo_id < 1 || nuevo_id > 999) { cout << "[!] ID fuera de rango (1-999)." << endl; break; }
        if (busqueda_de_operativo(nuevo_id) != NULL) { cout << "[!] Ese ID ya esta en uso." << endl; break; }
        //el ID es la clave de orden del arbol, no se edita en sitio: se clona con el ID nuevo, se borra
        //el original y se reinserta (misma via que la disrupcion) para no romper el Btree
        // si lo cambiaramos directo el arbol se desordena horrible
        Operativo *clon = new Operativo(nuevo_id, actual->nombre_clase, actual->bando_perteneciente,
                                        actual->hp_base, actual->clase_tipo, actual->fortaleza,
                                        actual->daño, actual->rapidez, actual->es_heroe);
        clon->salud = actual->salud;
        clon->ataque = actual->ataque;
        clonar_escudos(clon, actual->escudos_tope->tope);
        clonar_municiones(clon, actual->municiones_tope->frente);
        eliminar_operativo(actual->id_numerico);
        ordenacion_en_arbol(clon);
        actual = clon;
        cout << "[+] ID del operativo cambiado a " << nuevo_id << endl;
        break;
      }
      case 2: {
        cout << "[*] Cambiando el bando del operativo..." << endl;
        cout << "    Bando actual: " << (actual->bando_perteneciente == 1 ? "NEON" : "OMEGA") << endl;
        cout << "    1. Cambiar al bando contrario   2. Dejarlo igual" << endl;
        cout << ">> Su eleccion: ";
        int op; blindaje_entrada(op);
        if (op == 1) {
          actual->bando_perteneciente = (actual->bando_perteneciente == 1) ? 2 : 1;
          cout << "[+] Bando cambiado a " << (actual->bando_perteneciente == 1 ? "NEON" : "OMEGA") << endl;
        } else {
          cout << "[*] Bando sin cambios." << endl;
        }
        break;
      }
      case 3: {
        cout << "[*] Cambiando el nombre del operativo..." << endl;
        cout << ">> Nuevo nombre: ";
        string nombre; blindaje_texto(nombre);
        actual->nombre_clase = nombre;
        cout << "[+] Nombre cambiado a " << nombre << endl;
        break;
      }
      case 4: {
        cout << "[*] Cambiando el ataque del operativo..." << endl;
        cout << ">> Nuevo ataque: ";
        int atributo; blindaje_entrada(atributo);
        //freno el ataque al tope: un valor gigante desbordaria el int al sumarse con el daño del arma en combate
        if (atributo > tope_razonable || atributo < -tope_razonable) { cout << "[!] Fuera del tope razonable (+-" << tope_razonable << "). Valor no aplicado." << endl; break; }
        actual->ataque = atributo;
        cout << "[+] Ataque cambiado a " << atributo << endl;
        break;
      }
      case 5: {
        cout << "[*] Cambiando el HP del operativo..." << endl;
        cout << ">> Nuevo HP: ";
        int atributo; blindaje_entrada(atributo);
        //mismo tope para el HP, que tambien entra en las sumas/restas del combate
        if (atributo > tope_razonable || atributo < -tope_razonable) { cout << "[!] Fuera del tope razonable (+-" << tope_razonable << "). Valor no aplicado." << endl; break; }
        actual->hp_base = atributo;
        actual->salud = atributo;
        cout << "[+] HP cambiado a " << atributo << endl;
        break;
      }
      case 6: {
        cout << "[*] Cambiando la rapidez del operativo..." << endl;
        cout << ">> Nueva rapidez: ";
        int atributo; blindaje_entrada(atributo);
        if (atributo > tope_razonable || atributo < -tope_razonable) { cout << "[!] Fuera del tope razonable (+-" << tope_razonable << "). Valor no aplicado." << endl; break; }
        actual->rapidez = atributo;
        cout << "[+] Rapidez cambiada a " << atributo << endl;
        break;
      }
      case 7: {
        cout << "[*] Cambiando el estatus de heroe..." << endl;
        cout << "    Estatus actual: " << (actual->es_heroe ? "heroe" : "no heroe") << endl;
        cout << "    1. Alternar estatus   2. Dejarlo igual" << endl;
        cout << ">> Su eleccion: ";
        int op; blindaje_entrada(op);
        if (op == 1) {
          //al dejar de ser heroe se le desencolan troyano y disrupcion: las reglas las reservan a los heroes
          if (actual->es_heroe) {
            cout << "[!] Troyano y Disrupcion son exclusivas de heroes; al dejar de serlo se descartan de su arsenal." << endl;
            while (!cola_municiones_esta_vacia(actual) &&
                   (actual->municiones_tope->frente->tipo_blast == "TROYANO" ||
                    actual->municiones_tope->frente->tipo_blast == "DISRUPCION")) {
              pop_cola_municiones(actual);
            }
            actual->es_heroe = !actual->es_heroe;
          }
          else if (!actual->es_heroe) { //no es heroe y cambiara a serlo: necesitamos encolarle las habilidades de heroe
            //se que existe la posibilidad de que ya tenga troyano y disrupcion encolados, pero igual encolare otros mas (es explotable, lo se), pero eso
            //es el alma del crud
            actual->es_heroe = !actual->es_heroe;
            aplicar_habilidades_de_heroe(actual);
          }
          cout << "[+] Estatus de heroe: " << (actual->es_heroe ? "heroe" : "no heroe") << endl;
        } else {
          cout << "[*] Estatus sin cambios." << endl;
        }
        break;
      }
      case 8: actualizar_pila_escudos(actual);   break;
      case 9: actualizar_cola_municiones(actual); break;
      case 10: {
        cout << "[*] Eliminando el operativo (" << actual->id_numerico << ")..." << endl;
        eliminar_operativo(actual->id_numerico);
        actual = NULL;
        decision = 12;
        cout << "[+] Operativo eliminado del arbol." << endl;
        break;
      }
      case 11: {
        copiar_de_catalogo_en_modificar(actual);
        break; 
      }
      case 12: break;
      default: cout << "[!] Opcion invalida." << endl;
    }
  } while (decision != 12);

  if (actual != NULL) { //resumen final de los cambios
    cout << "[RESUMEN] Operativo tras las modificaciones:" << endl;
    cout << "  ID      : " << actual->id_numerico << endl;
    cout << "  Nombre  : " << actual->nombre_clase << endl;
    cout << "  Bando   : " << (actual->bando_perteneciente == 1 ? "NEON" : "OMEGA") << endl;
    cout << "  Heroe   : " << (actual->es_heroe ? "si" : "no") << endl;
    cout << "  HP      : " << actual->hp_base << endl;
    cout << "  Ataque  : " << actual->ataque << endl;
    cout << "  Rapidez : " << actual->rapidez << endl;
  }
}

//los .txt guardados en windows traen un \r pegado al final de cada linea 
//esta funcion se lo saca para que las comparaciones de nombres no fallen por ese caracter invisible
void quitar_cr(string &texto) {
  if (!texto.empty() && texto.back() == '\r')
    texto.pop_back();
}

//intento pasar una linea a entero sin que reviente: primero valido que sea numero puro
//y recien ahi uso stoi. Si no es numero o se pasa del rango de int, devuelvo false y no toco 'salida'
bool leer_entero_seguro(const string &linea, int &salida) {
  if (!es_entero_valido(linea)) return false;
  try { salida = stoi(linea); return true; }
  catch (...) { return false; } //el numero no cabe en un int
}

// parsear_stat es el que maneja el problema del XOR y los comentarios #
// si encuentra "-" devuelve 0, si hay # corta ahi, y trimmea espacios
// lo usamos para salud, rapidez, fortaleza y danio

//carga armas.txt al arreglo global. el formato es: 1ra linea cuantas armas hay, un separador, y despues
//un bloque de 6 lineas por arma (id, nombre, tipo, danio, municion, costo) separados por "---"
//si algo viene mal (no abre, cabecera rara, archivo cortado) deja el catalogo vacio y el juego tira de los predefinidos
void cargar_catalogo_armas() {
  totalArmas = 0;
  listaArmasGlobal = NULL;
  fstream documento("data/armas.txt");
  //que el archivo no este no es fatal: seguimos sin catalogo (con datos predefinidos)
  if (!documento.is_open()) {
    cout << "[!] Error: No se pudo abrir data/armas.txt" << endl;
    return;
  }
  //la primera linea dice cuantas armas hay, tiene que ser un numero valido si o si
  string linea;
  if (!getline(documento, linea) || !leer_entero_seguro(linea, totalArmas)) { //verifica. el guard verifica si hay numero, si es un entero valido y de paso asigna total_armas
    cout << "[!] Error: cabecera invalida en data/armas.txt (se esperaba un numero). Catalogo vacio." << endl;
    totalArmas = 0;
    return;
  }
  //corto numeros absurdos (negativos o gigantes) antes de reservar memoria, asi no revienta el new
  if (totalArmas < 0 || totalArmas > MAX_CATALOGO) {
    cout << "[!] Error: cantidad de armas fuera de rango (" << totalArmas << ") en data/armas.txt. Catalogo vacio." << endl;
    totalArmas = 0;
    return;
  }
  getline(documento, linea); //me como el separador "---" de la cabecera
  if (totalArmas == 0) { documento.close(); return; } //cabecera ok pero sin datos, no es error, no hay nada que leer
  listaArmasGlobal = new ArmaCatalogo[totalArmas];
  //leo arma por arma. 'ok' se apaga apenas falle cualquiera de las 6 lineas del bloque
  for (int bloque = 0; bloque < totalArmas; bloque++) { //esto es un sistema de "checkpoints" que va verificando uno por uno si el dato recolectado del archivo es valido
    //como ya se puede notar, esto es una logica de todo o nada. o viene todo valido, o no se usa nada y simplemente se corre la simulacion con los datos predefinidos
    string buffer;
    bool ok = true;
    ok = ok && getline(documento, buffer) && leer_entero_seguro(buffer, listaArmasGlobal[bloque].id);
    ok = ok && getline(documento, listaArmasGlobal[bloque].nombre);
    ok = ok && getline(documento, listaArmasGlobal[bloque].tipo);
    ok = ok && getline(documento, buffer) && leer_entero_seguro(buffer, listaArmasGlobal[bloque].danio);
    ok = ok && getline(documento, buffer) && leer_entero_seguro(buffer, listaArmasGlobal[bloque].muni);
    ok = ok && getline(documento, buffer) && leer_entero_seguro(buffer, listaArmasGlobal[bloque].costo);
    //ok fun ciona por booleanos. si se vuelve false, deja de ejecutarse el resto
    //si el archivo estaba cortado o corrupto, tiro todo lo cargado y dejo el catalogo vacio (nada a medias)
    if (!ok) {
      cout << "[!] Error: data/armas.txt truncado o corrupto en el bloque " << (bloque + 1)
           << " (la cabecera declaraba " << totalArmas << " armas). Carga abortada." << endl; //hay un fallo, borro todo lo que tenia
      delete[] listaArmasGlobal;
      listaArmasGlobal = NULL;
      totalArmas = 0;
      return;
    }
    //nombre y tipo son texto: les saco el \r de windows para que despues casen bien en las comparaciones
    quitar_cr(listaArmasGlobal[bloque].nombre);
    quitar_cr(listaArmasGlobal[bloque].tipo);
    getline(documento, linea); //separador "---" del bloque (en el ultimo puede faltar)
  }
  documento.close();
}

//carga escudos.txt, calcado a cargar_catalogo_armas pero con los 6 campos del escudo
//(id, nombre, tipo, absorcion, durabilidad, peso). si algo falla, se juega con los escudos fijos por clase
void cargar_catalogo_escudos() {
  cantEscudos = 0;
  catalogoEscudos = NULL;
  fstream documento("data/escudos.txt");
  if (!documento.is_open()) {
    cout << "[!] Error: No se pudo abrir data/escudos.txt" << endl;
    return;
  }
  //cabecera: primero cuantos escudos hay (numero valido) y despues el tope de cordura antes del new[]
  string linea;
  if (!getline(documento, linea) || !leer_entero_seguro(linea, cantEscudos)) {
    cout << "[!] Error: cabecera invalida en data/escudos.txt (se esperaba un numero). Catalogo vacio." << endl;
    cantEscudos = 0;
    return;
  }
  if (cantEscudos < 0 || cantEscudos > MAX_CATALOGO) {
    cout << "[!] Error: cantidad de escudos fuera de rango (" << cantEscudos << ") en data/escudos.txt. Catalogo vacio." << endl;
    cantEscudos = 0;
    return;
  }
  getline(documento, linea); 
  if (cantEscudos == 0) { documento.close(); return; }
  catalogoEscudos = new EscudoCatalogo[cantEscudos];
  //mismo esquema que armas: leo escudo por escudo, y si un bloque falla aborto y dejo el catalogo vacio
  for (int bloque = 0; bloque < cantEscudos; bloque++) {
    string buffer;
    bool ok = true;
    ok = ok && getline(documento, buffer) && leer_entero_seguro(buffer, catalogoEscudos[bloque].id);
    ok = ok && getline(documento, catalogoEscudos[bloque].nombre);
    ok = ok && getline(documento, catalogoEscudos[bloque].tipo);
    ok = ok && getline(documento, buffer) && leer_entero_seguro(buffer, catalogoEscudos[bloque].absorcion);
    ok = ok && getline(documento, buffer) && leer_entero_seguro(buffer, catalogoEscudos[bloque].durabilidad);
    ok = ok && getline(documento, buffer) && leer_entero_seguro(buffer, catalogoEscudos[bloque].peso);
    if (!ok) {
      cout << "[!] Error: data/escudos.txt truncado o corrupto en el bloque " << (bloque + 1)
           << " (la cabecera declaraba " << cantEscudos << " escudos). Carga abortada." << endl;
      delete[] catalogoEscudos;
      catalogoEscudos = NULL;
      cantEscudos = 0;
      return;
    }
    //el \r de windows fuera, asi los nombres casan despues en las comparaciones
    quitar_cr(catalogoEscudos[bloque].nombre);
    quitar_cr(catalogoEscudos[bloque].tipo);
    getline(documento, linea); //separador del bloque
  }
  documento.close();
}

//parsea una celda de stat de los .txt, que puede venir sucia:
//sabe manejar el "-" del xor (fortaleza/danio, donde uno de los dos no aplica) y los comentarios 
int parsear_stat(string linea) {
  quitar_cr(linea); //fuera el \r de windows si lo trae
  //si hay un "#" en la celda, de ahi para adelante es comentario: corto la linea y me quedo con lo de antes
  size_t pos_comentario = linea.find('#'); //busca el comment
  if (pos_comentario != string::npos) linea = linea.substr(0, pos_comentario); //agarro desde lo que tenia valido hasta lo que marco como commentario
  //salto los espacios de la izquierda hasta el primer caracter con contenido
  size_t inicio = 0;
  while (inicio < linea.size() && linea[inicio] == ' ') inicio++;
  //si no quedo nada, o arranca con "-", este stat no aplica (es el lado vacio del XOR): devuelvo 0
  if (inicio >= linea.size() || linea[inicio] == '-') return 0;
  //lo que sobro deberia ser un numero, si no lo es devuelvo 0 igual (dato seguro por defecto)
  int valor = 0;
  if (!leer_entero_seguro(linea.substr(inicio), valor)) return 0;
  return valor;
}

//carga una de las 3 pools (especie/personaje/heroe) desde su .txt. las 3 tienen el MISMO formato:
//cabecera con el total, y por entidad 6 lineas (id, nombre, fortaleza, danio, salud, rapidez) mas el "---"
//el detalle es el XOR, fortaleza y danio vienen uno con numero y el otro con "-", eso lo resuelve parsear_stat
PersonajePlantilla *cargar_entidades(string ruta, int &total) {
  total = 0; //estado seguro por defecto: si algo sale mal devuelvo NULL y total en 0
  fstream documento(ruta);
  if (!documento.is_open()) {
    cout << "[!] Error: No se pudo abrir " << ruta << endl;
    total = 0;
    return NULL;
  }
  //la cabecera dice cuantas entidades hay: exijo numero valido y dentro de un tope razonable
  string linea;
  if (!getline(documento, linea) || !leer_entero_seguro(linea, total)) {
    cout << "[!] Error: cabecera invalida en " << ruta << " (se esperaba un numero). Sin entidades." << endl;
    total = 0;
    return NULL;
  }
  if (total < 0 || total > MAX_CATALOGO) { //es un numero absurdo de entidades
    cout << "[!] Error: cantidad de entidades fuera de rango (" << total << ") en " << ruta << ". Sin entidades." << endl;
    total = 0;
    return NULL;
  }
  getline(documento, linea); //separador de la cabecera
  if (total == 0) { documento.close(); return NULL; } //no hay nada que leer: cierro
  PersonajePlantilla *plantillas = new PersonajePlantilla[total];

  //leo entidad por entidad. primero levanto las 6 lineas del bloque a variables sueltas y despues parseo
  for (int bloque = 0; bloque < total; bloque++) { //misma dinamica de checkpoints que en armas y escudos
    string fila_id, fila_f, fila_d, fila_s, fila_r;
    bool ok = (bool)getline(documento, fila_id)
           && (bool)getline(documento, plantillas[bloque].nombre)
           && (bool)getline(documento, fila_f)
           && (bool)getline(documento, fila_d)
           && (bool)getline(documento, fila_s)
           && (bool)getline(documento, fila_r);
    //el id delimita el bloque, asi que ese SI o SI tiene que ser entero valido (los stats son mas flexibles)
    if (ok) ok = leer_entero_seguro(fila_id, plantillas[bloque].id);
    //bloque cortado o corrupto: tiro el arreglo entero y devuelvo NULL, nada de datos a medias
    if (!ok) {
      cout << "[!] Error: " << ruta << " truncado o corrupto en el bloque " << (bloque + 1)
           << " (la cabecera declaraba " << total << " entidades). Carga abortada." << endl;
      delete[] plantillas;
      total = 0;
      return NULL;
    }
    //el nombre es texto (le saco el \r) y los 4 stats pasan por parsear_stat, que se encarga de el "-" del XOR y los "#"
    quitar_cr(plantillas[bloque].nombre);
    plantillas[bloque].fortaleza = parsear_stat(fila_f);
    plantillas[bloque].danio     = parsear_stat(fila_d);
    plantillas[bloque].salud     = parsear_stat(fila_s);
    plantillas[bloque].rapidez   = parsear_stat(fila_r);
    getline(documento, linea); //separador del bloque
  }
  documento.close();
  return plantillas;
}

//equipa solo el arma del catalogo de armas.txt, mapeada por hash del id (id % totalArmas)
void equipar_arma_desde_catalogo(Operativo *op, int id_para_hash) {
  if (totalArmas <= 0 || listaArmasGlobal == NULL) {
    return;
  }
  int idxArma = id_para_hash % totalArmas;
  NodoMunicion *nueva = new NodoMunicion;
  nueva->identificador_municion = listaArmasGlobal[idxArma].id;
  nueva->nombre_arma = listaArmasGlobal[idxArma].nombre;
  nueva->tipo_blast = listaArmasGlobal[idxArma].tipo;
  nueva->daño = listaArmasGlobal[idxArma].danio;
  nueva->municion = listaArmasGlobal[idxArma].muni;
  nueva->costo_uso = listaArmasGlobal[idxArma].costo;
  nueva->sig_municion = NULL;
  push_cola_municiones(op, nueva);
}

//equipa solo el escudo del catalogo de escudos.txt, mapeado por hash del id (id % cantEscudos)
void equipar_escudo_desde_catalogo(Operativo *op, int id_para_hash) {
  if (cantEscudos <= 0 || catalogoEscudos == NULL) {
    return;
  }
  int idxEscudo = id_para_hash % cantEscudos;
  NodoEscudo *nuevoEscudo = new NodoEscudo;
  nuevoEscudo->identificador_escudo = catalogoEscudos[idxEscudo].id;
  nuevoEscudo->nombre_escudo = catalogoEscudos[idxEscudo].nombre;
  nuevoEscudo->tipo_escudo = catalogoEscudos[idxEscudo].tipo;
  nuevoEscudo->absorcion = catalogoEscudos[idxEscudo].absorcion;
  nuevoEscudo->durabilidad = catalogoEscudos[idxEscudo].durabilidad;
  nuevoEscudo->peso = catalogoEscudos[idxEscudo].peso;
  push_pila_escudos(op, nuevoEscudo);
}

void equipar_operativo_desde_catalogo(Operativo *op, int id) { //Mapea al catalogo mediante ID % 5 (como un hasheo) y equipa al operativo las armas y
  //escudos que mando ese hasheo
  equipar_arma_desde_catalogo(op, id);
  equipar_escudo_desde_catalogo(op, id);
}

void liberar_catalogos() { //liberaciones de catalogos (evita lekeos)
  if (listaArmasGlobal != NULL) {
    delete[] listaArmasGlobal;
    listaArmasGlobal = NULL;
  }
  if (catalogoEscudos != NULL) {
    delete[] catalogoEscudos;
    catalogoEscudos = NULL;
  }
  if (catalogoEspecies != NULL) {
    delete[] catalogoEspecies;
    catalogoEspecies = NULL;
  }
  if (catalogoPersonajes != NULL) {
    delete[] catalogoPersonajes;
    catalogoPersonajes = NULL;
  }
  if (catalogoHeroes != NULL) {
    delete[] catalogoHeroes;
    catalogoHeroes = NULL;
  }
  cout << "[SISTEMA] Memoria de catalogos liberada." << endl;
}

//descripcion breve (1 linea) de la mecanica principal de cada arma del catalogo
string codex_arma(const string &nombre) {
  if (nombre == "Cañón de Plasma Pesado")              return "Daño directo puro, sin extras. El arma mas simple y confiable.";
  if (nombre == "Rifle Francotirador Gauss")           return "Precision: +10% del ataque real que PERFORA la resistencia del escudo.";
  if (nombre == "Espada de Iones")                     return "Cuerpo a cuerpo: +20% extra SOLO contra la Barrera de Energia Cinetica.";
  if (nombre == "Granada de Pulso Electromagnético")   return "Area: si el rival usa Proyector Deflector, reparte el daño a TODO el nodo.";
  if (nombre == "Inyector de Malware")                 return "Hackeo: daño normal y ademas baja -20 la rapidez del objetivo (clamp a 0).";
  return "Arma de catalogo: daño directo.";
}

//descripcion breve (1 linea) de la mecanica principal de cada escudo del catalogo
string codex_escudo(const string &nombre) {
  if (nombre == "Barrera de Energía Cinética")    return "Escudo personal: absorcion simple. La Espada de Iones le hace +20%.";
  if (nombre == "Proyector de Campo Deflector")   return "Escudo de area: reparte el daño de la Granada EMP entre los aliados del nodo.";
  if (nombre == "Blindaje Reactivo")              return "Thorns: devuelve al atacante el daño que su resistencia absorbio.";
  if (nombre == "Cortafuegos Cuántico")           return "Ciber-defensa: INMUNE al Troyano (control mental). Stats muy altos.";
  if (nombre == "Módulo de Camuflaje Óptico")     return "Evasion: esquiva un 30% adicional del ataque antes de absorber.";
  return "Escudo de catalogo: absorcion simple.";
}

//menu informativo con todo el arsenal: armas y escudos de catalogo, blasts simples de
//tropa y las habilidades de heroe (troyano / disrupcion). solo lectura, no toca el arbol
void mostrar_codex() {
  cout << "==================================================" << endl;
  cout << "        MENU INFORMATIVO YGGDRASIL  |  ARMAS Y ESCUDOS       " << endl;
  cout << "==================================================" << endl;
  cout << "(Resistencia del escudo = durabilidad / 10, en %. Cada disparo gasta 30 de municion base.)" << endl;
  cout << "(COSTO DE USO del arma: encarece el gasto de municion por disparo en el % de sus primeros" << endl;
  cout << " 2 digitos. Ej: costo 120 = +12% = gasto de 33 por disparo.)" << endl;
  cout << "(PESO del escudo: agranda el desgaste de durabilidad por golpe recibido, mismo sistema de" << endl;
  cout << " porcentaje. Desgaste base: 50. Un escudo pesado pierde resistencia mas rapido.)" << endl;
  cout << "(escudos y armas se asignan mediante un HASHEO por ID: f(hash): ID % TotalArmas/TotalEscudos)" << endl;

  cout << endl << "--- ARMAS DE CATALOGO (armas.txt) ---" << endl;
  for (int i = 0; i < totalArmas; i++) {
    cout << " [" << listaArmasGlobal[i].id << "] " << listaArmasGlobal[i].nombre
         << "  (" << listaArmasGlobal[i].tipo << ")  Dano " << listaArmasGlobal[i].danio
         << " | Muni " << listaArmasGlobal[i].muni << " | Costo " << listaArmasGlobal[i].costo
         << " (~" << (listaArmasGlobal[i].muni / gasto_de_municion(listaArmasGlobal[i].costo)) << " disparos)" << endl;
    cout << "      " << codex_arma(listaArmasGlobal[i].nombre) << endl;
  }

  cout << endl << "--- ESCUDOS DE CATALOGO (escudos.txt) ---" << endl;
  for (int i = 0; i < cantEscudos; i++) {
    cout << " [" << catalogoEscudos[i].id << "] " << catalogoEscudos[i].nombre
         << "  (" << catalogoEscudos[i].tipo << ")  Absorcion " << catalogoEscudos[i].absorcion
         << " | Resistencia " << (catalogoEscudos[i].durabilidad / 10) << "%"
         << " | Peso " << catalogoEscudos[i].peso
         << " (desgaste " << desgaste_de_durabilidad(catalogoEscudos[i].peso) << "/golpe)" << endl;
    cout << "      " << codex_escudo(catalogoEscudos[i].nombre) << endl;
  }

  cout << endl << "--- BLASTS SIMPLES (tropa y clases predefinidas) ---" << endl;
  cout << " LASER   Daño 100 | Muni 75  | Costo 20 : blast directo, equilibrado." << endl;
  cout << " EMP     Daño 120 | Muni 50  | Costo 30 : blast directo fuerte, pocos usos." << endl;
  cout << " RACIMO  Daño 80  | Muni 150 | Costo 15 : blast directo flojo, muchos usos." << endl;

  cout << endl << "--- HABILIDADES DE HEROE (un solo uso, no hacen daño directo) ---" << endl;
  cout << " TROYANO    : CONTROL MENTAL. Cambia al enemigo a tu bando. Lo bloquea el" << endl;
  cout << "              Cortafuegos Cuantico. Se consume aunque rebote en la inmunidad." << endl;
  cout << " DISRUPCION : REUBICACION. Mueve al enemigo a un nuevo ID del arbol (te lo pide" << endl;
  cout << "              al usarla). La reubicacion se aplica al cierre del turno." << endl;
  cout << "==================================================" << endl;
}

void centro_de_mando() {
  int directriz = 0;

  while (directriz != 4) {
    limpiar_terminal(); // menu siempre en pantalla limpia (si la limpieza esta activa)
    cout << "==========================================" << endl;
    cout << "   CENTRO DE MANDO: OPERACION YGGDRASIL   " << endl;
    cout << "==========================================" << endl;
    cout << "1. INICIAR GUERRA (Flujo de turnos)" << endl;
    cout << "2. INFORMATIVO: ARMAS Y ESCUDOS (informacion explicativa de escudos y armas)" << endl;
    cout << "3. LIMPIEZA DE PANTALLA: " << (g_limpiar_pantalla ? "ON" : "OFF") << endl;
    cout << "4. SALIR DEL SIMULADOR" << endl;
    cout << ">> Ingrese directriz: ";

    blindaje_entrada(directriz);

    switch (directriz) {

    case 1: { //iniciar la guerra completa (siempre 10 turnos: 5 NEON + 5 OMEGA)
      cout << "[SISTEMA] Iniciando Operacion Yggdrasil." << endl;
      g_total_inserciones = 0; //reset por si se jugo antes
      flujo_de_turnos();
      //la guerra termina aqui: libero los operativos supervivientes del arbol (esta rama sale del
      //menu sin pasar por el case 4, asi que sin esto quedaban sin liberar al cerrar el programa)
      limpieza_final(Arbol);
      Arbol = NULL;
      directriz = 4; //salir del menu al terminar la guerra
      break;
    }

    case 2: { //menu informativo de armas, escudos y habilidades
      mostrar_codex();
      break;
    }

    case 3: { //togglear la limpieza de pantalla
      g_limpiar_pantalla = !g_limpiar_pantalla;
      cout << "[SISTEMA] Limpieza de pantalla " << (g_limpiar_pantalla ? "ACTIVADA" : "DESACTIVADA") << "." << endl;
      break;
    }

    case 4: {
      limpieza_final(Arbol);
      Arbol = NULL;
      cout << "[SISTEMA] Yggdrasil desconectado." << endl;
      break;
    }

    default: {
      cout << "[!] Directriz invalida. Por favor seleccione una opcion del 1 al 4." << endl;
      break;
    }
    }

    //pausa para que el jugador alcance a leer el resultado antes de limpiar y redibujar el menu
    //no pausa al salir (directriz == 4) ni si la limpieza esta desactivada
    if (directriz != 4) pausar();
  }
}

// //

// Las variables que mas se usaran (si no todas) estan dentro de los structs. Y
// la lista principal de acceso a todo (o el puntero jefe) Esta como variable
// global, asi que creo que no deberia haber problemas de dependencia (con
// respecto a las variables)

int main() {
  // aca arranca todo. primero srand para que los dados y ids random salgan distintos cada vez
  srand(time(NULL));

  // cargamos los catalogos de armas y escudos desde los txt
  // si fallan, el programa usa los predefinidos por clase (modo 2)
  cargar_catalogo_armas();
  cargar_catalogo_escudos();

  // aca cargamos las 3 pools de plantillas: especie (basica), personajes (elite) y heroes
  // todas usan la misma struct PersonajePlantilla porque el formato es igual en los 3 txt
  // el XOR de fortaleza/danio se maneja adentro en el constructor
  catalogoEspecies = cargar_entidades("data/especie.txt", totalEspecies);
  catalogoPersonajes = cargar_entidades("data/personajes.txt", totalPersonajes);
  catalogoHeroes = cargar_entidades("data/heroes.txt", totalHeroes);

  // entramos al menu principal, de aca sale toda la magia (guerra, codex, etc)
  centro_de_mando();

  // al salir limpiamos los catalogos que creamos con new[]
  // el arbol ya se limpia adentro de la guerra con limpieza_final
  liberar_catalogos();
  return 0;
}
