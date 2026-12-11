/* 
 * Descripción: Proyecto base con esquema, definiciones y programa demo
 * Programa demo: parpadeo de todos los segmentos de los dígitos extremos del display (D1-D4)
 * y enviar información a la consola o pantalla (Virtual Terminal)
 *
 * Creado: 		09 septiembre 2026
 * Autor:		Cathaysa María Moreno Cabrera
*/


// Definición para pulsadores
// PORTC: PC[7:0] --> PINES 30-31-32-33-34-35-36-37
#define PRIGHT  30    //	PC[7] pulsador right 
#define PDOWN   31    //	PC[6]		"" 		down
#define PLEFT   32    //	PC[5]		"" 		left
#define PENTER 	33    //	PC[4]		"" 		entrar
#define PUP     34    //	PC[3]		"" 		up
#define SPEAKER 37    // 	PC[0]					speaker 


// Definiciones para teclado/cátodos de display (para el manejo de los 4 dígitos del display de forma entrelazada)
// PORTL: PL[7:0] --> PINES 42-43-44-45-46-47-48-49
//														 R1-R2-R3-R4-D1-D2-D3-D4 --> FILAS_TECLADO (R) | CÁTODOS DISPLAY (D)

#define D4    0xFE    	// 1111 1110	 visualiza 	unidades y pull-up para las filas del teclado
#define D3    0xFD    	// 1111 1101 		"		decenas y pull-up para las filas del teclado
#define D2    0xFB    	// 1111 1011 		"		centenas y pull-up para las filas del teclado
#define D1    0xF7    	// 1111 0111 		"		millares y pull-up para las filas del teclado
#define DOFF  0xFF  	// 1111 1111 	todos los dígitos apagados y pull-up para las filas del teclado
#define DON   0xF0    	// 1111 0000 	todos los dígitos activos (cátodos comunes a "0") y pull-up para las filas del teclado


//Otra forma de definición de señales de cátodos para el manejo de forma individual 
#define punidad 	49   			// El pin 49 controla el cátodo común del dígito de las unidades (D4)
#define pdecena 	48   			// El pin 48 controla el cátodo común del dígito de las decenas (D3)
#define pcentena 	47   			// El pin 47 controla el cátodo común del dígito de las centenas (D2)
#define pmillar		46   			// El pin 46 controla el cátodo común del dígito de las unidades de millar (D1)



// Mapeo matricial para las teclas del teclado
char teclado_map[][3] = { {'1','2','3'},
                        {'4','5','6'},
                        {'7','8','9'},
                        {'*','0','#'}};

int contador = 0;				//lo que aparece en el display
int incremento = 1;
long time_old = 0L;
long time_now = 0L;
int contador_max_999 = 999;
int contador_max_99 = 99;
int opcion = 0;					//las diferentes opciones que se le ofrece al usuario
int respuesta = 0;				//respuesta del usuario en la terminal al elegir las opciones
volatile int digito = 0;
String ultimo_caracter = "";
String buffer = "";

int tabla7seg[] = {0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F,0x77,0x7C,0x39,0x5E,0x79,0x71};	//numeros del teclado del display

void setup() {
  
	// Inicialización del canal serie para comunicarnos a traves de una consola (ventana) en la pantalla del PC
	Serial.begin(9600);		// inicialización del canal serie para comunicarnos con:
								// Arduino IDE --> "Herramientas/monitor serie" en la plataforma Arduino
								// Proteus --> consola en Proteus (VIRTUAL TERMINAL)
	
	//Programación del PORTA de salida. Conexión a los segmentos a-b-c-d-e-f-g-dp del display 7-segmentos)
	DDRA = 0xFF;    		// También se puede expresar en binario con B11111111 (DDRA = B1111111;)
	
	// Escritura en el PORTA --> Todos los segmentos a "1": encendidos
	PORTA = 0xFF;  			// o también B11111111
	
	// Programación del PORTL --> R1-R2-R3-R4-D1-D2-D3-D4     Rn:input (filas_teclado) | Dn:output (cátodos comunes) 
	DDRL = 0x0F;			// PL[7:4] entradas (filas del teclado: R1-R2-R3-R4)
									// PL[3:0] salidas (cátodos comunes display/columnas del teclado: D1-D2/C3-D3/C2-D4/C1
									
	// Escritura en el PORTL								
	PORTL = 0xFF; 			// activación resistencias de pull-up en las entradas de las filas de teclado PL[7:4]; display off


	// Programación del PORTC
	DDRC = B00000001; 		// 0x01:Todos los bits de entrada menos PC0 que es de salida (speaker)
	
	// Escritura en el PORTC
	PORTC = B11111110;		// 0xFE: activación de todas las resistencias de pull-up excepto la de PC0
	
	// otra forma de declarar un pin de entrada o salida
	
	// declarar el pin 13 (led del sistema) de salida
	pinMode(13, OUTPUT);	// pin 13 (PB7) de salida. OUTPUT = 1; INPUT = 0

	// otra forma...
	pinMode(13,1);	
	pinMode(18,0);		//pin de la interrupcion INT3
	
	//cli(), EICRA Y EIMSK y sei()-> para habilitar y deshabilitar las interrupciones
	cli();
	EICRA = B01000000;
	EIMSK = B00001000;
	sei();

	mostrar_menu();		//para no tener todos los prints sueltos

}

void mostrar_menu(){
	Serial.println("****************************************************************************************");
	Serial.println("* ----------------------------------MENÚ DE OPCIONES---------------------------------- *");
	Serial.println("* 1.- Modo normal de visualización (tres dígitos): OFF-centenas-decenas-unidades:      *");
	Serial.println("* 2.- Modo reducido-inferior de visualización (dos dígitos): OFF-OFF-decenas-unidades: *");
	Serial.println("* 3.- Modo reducido-superior de visualización (dos dígitos): decenas-unidades-OFF-OFF: *");
	Serial.println("* ------------------------------------------------------------------------------------ *"); 
	Serial.println("****************************************************************************************");
	Serial.print("Elija una opción: ");	
}

void pitido(){
	tone(37, 100, 100);
}

void pulsadores(){

	//pup
	//para leer botones usamos digitalRead
	if (digitalRead(PUP) == 0){
		time_now = millis();
		if ((time_now  - time_old) > 600) {
			contador = contador + incremento;
			time_old = time_now;
		}
		pitido();
		if (opcion == 1){
			if (contador > contador_max_999){
				contador = 0;
			}
		}
		if (opcion == 2 || opcion == 3){
			if (contador > contador_max_99){
				contador = 0;
			}
		}
	}

	//pdown 
	if (digitalRead(PDOWN) == 0){
		time_now = millis();
		if ((time_now  - time_old) > 600) {
			contador = contador - incremento;
			time_old = time_now;
		}
		pitido();
		if (opcion == 1){
			if (contador < 0){
				contador = 999;
			}
		}
		if (opcion == 2 || opcion == 3){
			if (contador < 0){
				contador = 99;
			}
		}
	}

	//penter 
	if (digitalRead(PENTER) == 0){
		time_now = millis();
		if ((time_now  - time_old) > 600) {
			contador = 0;
			time_old = time_now;
		}
		pitido();
		
	}
	
	//pleft 
	if (digitalRead(PLEFT) == 0){
		time_now = millis();
		if ((time_now  - time_old) > 600) {
			incremento = 1;
			time_old = time_now;
		}	
		pitido();
	}

	//pright 
	if (digitalRead(PRIGHT) == 0){
		time_now = millis();
		if ((time_now  - time_old) > 600) {
			incremento = 2;
			time_old = time_now;
		}	
		pitido();	
	}
}

void teclado(int col){
	
	int fila = PINL >> 4;
	if (fila == 15) {return;}

	if (fila != 15){
		time_now = millis();
		if ((time_now - time_old) > 500){
			switch(fila){		//miramos que fila se activó
				case 7:			//case 7 porque 0111 -> fila 0
					buffer = buffer + teclado_map[0][col];
				break;
				
				case 11:			//case 11 porque 1011 -> fila 1
					buffer = buffer + teclado_map[1][col];
				break;
				
				case 13:			//case 13 porque 1101 -> fila 2
					buffer = buffer + teclado_map[2][col];
				break;
				
				case 14:			//case 14 porque 1110 -> fila 3
					buffer = buffer + teclado_map[3][col];
				break;
			}
			time_old = time_now;
		}
	}	//espera aqui hasta que la tecla deje de ser pulsada

	ultimo_caracter = buffer.charAt(buffer.length()-1);
    if (ultimo_caracter == "#") {
		contador = buffer.toInt();
		buffer = "";
	}

}


ISR(INT3_vect){
	//PORTA = 0x00;		
	PORTL = DOFF;	
	switch(digito){
		case 0:
	       //visualizacion de UDS
			if (opcion == 1 || opcion == 2){
				PORTA = tabla7seg[contador % 10];
			} else {
				PORTA = 0x00;
			}
			PORTL = D4;	
			teclado(digito);
			digito++;
			break;
	     
		case 1:
		//visualizacion de DEC
		if (opcion == 1 || opcion == 2){
			PORTA = tabla7seg[int(contador/10) % 10];		
			} else{
				PORTA = 0x00;
			}
			PORTL = D3;
			teclado(digito);
			digito++;
			break;
	      
		case 2:
		//visualizacion de CEN
			if (opcion == 1){
				PORTA = tabla7seg[(int(contador/100)%10)];
			}else if(opcion == 3){
				PORTA = tabla7seg[contador % 10];
			}else{
				PORTA = 0x00;
			}
			PORTL = D2; 		
			teclado(digito);
			digito++;
			break;

		case 3:
		if (opcion == 3){
			PORTA = tabla7seg[int(contador/10) % 10];	
		}else{
			PORTA = 0x00;
		}
		PORTL = D1;
		digito = 0;
		break;
		
	}
}




void loop() {

  // Acciones que se repiten indefinidamente
	
	// envío de un mensaje a Virtual Terminal de Proteus o Monitor serie (PC)
	// Si al simular no aparece la consola automáticamente entonces se ha de seleccionar de forma manual (al menos
	// la primera vez que se simule). Para ello, seleccione la pestaña Debug y haga click en "Virtual Terminal" cuando 
	// se esté en modo simulación (running).
	
	pulsadores();

	if (Serial.available() > 0){
		respuesta = Serial.readString().toInt();
		Serial.println(respuesta);
		if (respuesta >= 1 && respuesta <= 3){	
			if (opcion != respuesta){
				opcion = respuesta;
				digito = 0;
				Serial.print("Opcion elegida: ");
				Serial.println(opcion);
				Serial.print("\r\nElija una opcion: ");
			}
		}		
	}


	
  }

