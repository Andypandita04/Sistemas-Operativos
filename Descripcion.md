##El menor tiempo restante a continuación

Una versión apropiativa del algoritmo tipo el trabajo más corto primero es el menor tiempo restante a continuación (SRTN, Shortest Remaining Time Next). 
Con este algoritmo, el planificador
siempre selecciona el proceso cuyo tiempo restante de ejecución sea el más corto. De nuevo, se debe conocer el tiempo de ejecución de antemano. Cuando llega un nuevo trabajo, su tiempo total se
compara con el tiempo restante del proceso actual. Si el nuevo trabajo necesita menos tiempo para
terminar que el proceso actual, éste se suspende y el nuevo trabajo se inicia. Ese esquema permite
que los trabajos cortos nuevos obtengan un buen servicio.

Pseudocodigo :
 espera <- []  // lista de procesos en espera, con puntero a su entidad en procesos
 procesos <- proceso[] // lista de procesos leidos txt
 procesoActual <- /vacio
 procesoNuevo <- /vacio
 numProces <- 0 // Procesos leidos
 tiempo <- 0  // tiempo del procesador 
 DO{
   procesoNuevo <- nuevoProceso() // regresa proceso si coincide su arrive con el 
                                    // tiempo actual

   if(not (llegaNuevoProceso)  ){ 
      nuevo <- actualizaProceso() // simula un momento de ejecucion 
                                            //en el  procesador 
      if( terminoProceso(procesoActual) ){
        procesoActual <- siguienteMejorRemaining() // escoger siguiente mejor remaining

   }else { // si llega proceso nuevo
      procesoAux = procesoActual
      procesoActual = mejorRemaining(procesoNuevo, procesoActual)

      if(procesoNuev0==procesoActual){
        insertarEnEspera(procesoAux)
      }else{
        insertarEnEspera(procesoNuevo)
      }
   }
 }WHILE( procesos[]!= /vacio || espera!=[] )
    
    



##El trabajo más corto primero
Ahora analicemos otro algoritmo de procesamiento por lotes no apropiativo, que supone que los
tiempos de ejecución se conocen de antemano. Por ejemplo, en una compañía de seguros las personas pueden predecir con bastante precisión cuánto tiempo se requerirá para ejecutar un lote de 1000
reclamaciones, ya que se realiza un trabajo similar cada día. Cuando hay varios trabajos de igual
importancia esperando a ser iniciados en la cola de entrada, el planificador selecciona el trabajo
más corto primero (SJF, Shortest Job First). Analice la figura 2-40. Aquí encontramos cuatro trabajos (A, B, C y D) con tiempos de ejecución de 8, 4, 4 y 4 minutos, respectivamente. Al ejecutarlos en ese orden, el tiempo de respuesta para A es de 8 minutos, para B es de 12 minutos, para C es
de 16 minutos y para D es de 20 minutos, para un promedio de 14 minutos
Ahora consideremos ejecutar estos cuatro trabajos usando el trabajo más corto primero, como
se muestra en la figura 2-40(b). Los tiempos de respuesta son ahora de 4, 8, 12 y 20 minutos, para
un promedio de 11 minutos. Probablemente sea óptimo el algoritmo tipo el trabajo más corto primero. Considere el caso de cuatro trabajos, con tiempos de ejecución de a, b, c y d, respectivamente. El primer trabajo termina en el tiempo a, el segundo termina en el tiempo a  b, y así en lo
sucesivo. El tiempo promedio de respuesta es (4a  3b  2c  d)/4. Está claro que a contribuye
más al promedio que los otros tiempos, por lo que debe ser el trabajo más corto, con b a continuación, después c y por último d como el más largo, ya que sólo afecta a su tiempo de retorno. El mismo argumento se aplica con igual facilidad a cualquier número de trabajos.
Vale la pena observar que el trabajo más corto primero es sólo óptimo cuando todos los trabajos están disponibles al mismo tiempo. Como ejemplo contrario, considere cinco trabajos (del A al
E) con tiempos de ejecución de 2, 4, 1, 1 y 1, respectivamente. Sus tiempos de llegada son 0, 0, 3,
3 y 3. Al principio sólo se pueden elegir A o B, ya que los otros tres trabajos no han llegado todavía. Utilizando el trabajo más corto primero, ejecutaremos los trabajos en el orden A, B, C, D, E para un tiempo de espera promedio de 4.6. Sin embargo, al ejecutarlos en el orden B, C, D, E, A hay
una espera promedio de 4.4