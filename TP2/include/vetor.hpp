#ifndef VETOR_HPP
#define VETOR_HPP

template <typename T>

class vetor{

    private:
    T* _array;                  ///< array que armazena os valores do tipo escolhidp
    int _size;                  ///< tamanho atual do array
    int _capacity;              ///< capacidade máxima do array (numero de posições que ele possui)

    /**
     * @brief método responsável por aumentar (dobrar) a capacidade do array sempre que
     *        sua capacidade máxima é atingida.
     */
    void resize(){
        _capacity *= 2;
        T* new_array = new T[_capacity];
        
        for(int i = 0; i < _size; i++){
            new_array[i] = _array[i];
        }
        
        delete[] _array;
        _array = new_array;
    }

    public:

//CONSTRUTORES E DESTRUTORES----------

    /**
     * @brief construtor padrão de vetor, inicializa seu tamanho com 0 e sua capacidade maxima com 1
     */
    vetor(){
        _size = 0;
        _capacity = 1;
        _array = new T[_capacity];
    }

    /**
     * @brief construtor com parâmetro de vetor, inicializa seu tamanho com 0 e sua capacidade com n
     * @param n representa a capacidade do vetor
     */
    vetor(int n){
        _size = 0;
        _capacity = n;
        _array = new T[_capacity];
    }

    /**
     * @brief construtor de copia do vetor, recebe um outro vetor do mesmo tipo e cria um novo vetor
     * a partir dele
     * @param outro_vetor representa o vetor a ser copiado.
     */
    vetor(const vetor<T>& outro_vetor) {
        _capacity = outro_vetor._capacity;
        _size = outro_vetor._size;
        _array = new T[_capacity];
        for (int i = 0; i < _size; i++) {
            _array[i] = outro_vetor._array[i];
        }
    }

    /**
     * @brief destrutor de vetor, desaloca a memória alocada _array
     */
    ~vetor() {
    delete[] _array;
    }

//-----------------------------------
//ORDENAÇÃO--------------------------

    //QUICKSORT

    /**
     * @brief recebe dois itens e troca seus valores
     * @param item1 primeiro item a ser trocado
     * @param item2 segundo item a ser trocado
     */
    void swap(T& item1, T& item2){
        T aux = item1;
        item1 = item2;
        item2 = aux;
    }

    /**
     * @brief o método partition faz parte da implementação do algoritmo quicksort
     *        durante sua execução, percorre o array de itens da esquerda para direita
     *        até achar um item na posição i menor que o pivô escolhido e após isso, da
     *        direita para esquerda até achar um elemento maior que o pivô, por fim troca
     *        os itens de i e j de lugar
     * 
     * @param esq posição mais a esquerda do vetor repartido
     * @param dir posição mais a direita do vetor repartido
     * @param i   posição do item i
     * @param j   posição do item j
     * @param metodo_de_comparacao metodo escolhido para definir qual comparação o algoritmo usará para ordenar o vetor
     */
    void partition(int esq, int dir, int& i, int& j, bool (*metodo_de_comparacao)(T item1, T item2)){
        
        i = esq;
        j = dir;
        T pivot = _array[(i+j)/2];

        do{
            while(metodo_de_comparacao(_array[i],pivot)) i++;
            while(metodo_de_comparacao(pivot, _array[j])) j--;
            if(i <= j){
                swap(_array[i], _array[j]);
                i++;
                j--;
            }
        } while (i <= j);
    }

    /**
     * @brief método responsável por chamar as diferentes partições do vetor a ser ordenado
     * @param esq posição mais a esquerda da partição do vetor no momento em que o método é chamado
     * @param dir posição mais a direita da partição do vetor no momento em que o metodo é chamado
     * @param metodo_de_comparacao metodo escolhido para definir a comparação que o algoritmo usará para ordenar o vetor
     */
    void order(int esq, int dir, bool (*metodo_de_comparacao)(T item1, T item2)){

        int i, j;
        
        partition(esq, dir, i, j, metodo_de_comparacao);        
        if(esq < j) order(esq, j, metodo_de_comparacao);
        if(i < dir) order(i, dir, metodo_de_comparacao);
    }

    /**
     * @brief implementação do algoritmo quicksort para ordenação
     * @param metodo_de_comparacao metodo escolhido para definir a comparação que o algoritmo usará para ordenar o vetor
     */
    void quicksort(bool (*metodo_de_comparacao)(T item1,T item2)){
        if (_size <= 1) return;
        order(0,_size-1, metodo_de_comparacao);
    }

    //INSERTIONSORT

    /**
     * @brief implementação do algoritmo insertionsort para ordenação
     * @param metodo_de_comparacao metodo escolhido para definir a comparação que o algoritmo usará para ordenar o vetor
     */
    void insertionsort(bool(*metodo_de_comparacao)(T item1, T item2)){
        if (_size <= 1) return;
        T aux;
        for(int i=1; i<_size; i++){
            aux = _array[i];
            int j = i-1;
            while((j>=0) && metodo_de_comparacao(aux, _array[j])){
                _array[j+1] = _array[j];
                j--;
            }
            _array[j+1] = aux;
        }
    }
//-----------------------------------

    /**
     * @brief getter do vetor
     * @param num posição do vetor que se deseja obter o item
     * @return item na posição solicitada (num)
     */
    T& get(int num){
        return _array[num];
    }

    /**
     * @brief adiciona um item na última posição do vetor
     * @param item item a ser adicionado
     */
    void push_back(T item){
        if(_size>=_capacity) resize();
        _array[_size] = item;
        _size++;
    }

    /**
     * @brief remove um item do vetor
     * @param pos posicao do item a ser removido
     */
    void remove(int pos){
        for (int i=pos; i<_size-1; i++){
            _array[i] = _array[i+1];
        }
    _size--;
    }
    
    /**
     * @brief getter de _size
     * @return retorna o tamanho atual do vetor
     */
    int get_size(){
        return _size;
    }

    /**
     * @brief limpa o vetor, destrui o vetor antigo e redefine seu tamanho
     */
    void clean(){
        delete[] _array;
        _size = 0;
        _capacity = 1;
        _array = new T[_capacity];
    }
    
    /**
     * @brief sobrecarga do operador de copia "=" para copiar vetores
     * @param outro_vetor vetor a ser copiado
     * @return o ponteiro para o vetor a que a copia foi feita
     */
    vetor<T>& operator=(const vetor<T>& outro_vetor) {
        if (this != &outro_vetor) {
            delete[] _array;
            _capacity = outro_vetor._capacity;
            _size = outro_vetor._size;
            _array = new T[_capacity];
            for (int i = 0; i < _size; i++) {
                _array[i] = outro_vetor._array[i];
            }
        }
        return *this;
    }
};

//-----------------------------------

#endif
