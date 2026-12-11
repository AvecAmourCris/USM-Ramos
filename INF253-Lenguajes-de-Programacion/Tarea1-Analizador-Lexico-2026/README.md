# Analizador léxico del relato de un partido · INF253 Lenguajes de Programación (2026)

Nombre: Cristóbal Alonso Uteau González

### Instrucciones de ejecución:

1. Colocar el archivo 'relator.txt' en el mismo directorio que el archivo 'analizador.py'.
2. Abrir una terminal o línea de comandos en el directorio donde se encuentran ambos archivos.
3. Ejecutar python analizador.py

En este caso, se consideró que el archivo relator.txt siempre comienza con dos líneas de alineación de equipos y que el minuto [0'] siempre menciona a un jugador para asignar la posesión inicial. Además, se asume que los nombres de jugadores y equipos solo contienen letras del alfabeto español (con tildes y ñ), tal como se especifica en el EBNF, y que no aparecen espacios ni guiones en los nombres (ej. "Manchester City" se escribe como "ManchesterCity", aclarado por el ayudante corrector).

El formato del archivo es el siguiente:

- Dos líneas con la etiqueta [ALINEACION] indicando los equipos y sus jugadores.
- Línea con [0'] que menciona al jugador que inicia el partido.
- Luego, una serie de eventos (pases, tiros, robos, faltas, goles, tarjetas, cambios, tiempo extra) en el formato especificado por el EBNF.
- Cada línea válida comienza con un corchete '[' (etiqueta o minuto).
- Las líneas vacías o con solo espacios son ignoradas.

Para el cálculo de posesión, se acumula el tiempo transcurrido entre eventos válidos, asignándolo al equipo que tiene la posesión del balón. La posesión cambia en los siguientes casos:

- Gol: el equipo que recibe el gol obtiene la posesión.
- Falta: el equipo que recibe la falta obtiene la posesión.
- Robo: el equipo del jugador que roba obtiene la posesión.
- Los pases y tiros no modifican la posesión (el equipo mantiene el balón).

Las tarjetas se registran individualmente por jugador, pudiendo acumular múltiples amarillas y una roja explícita. Cada tarjeta válida suma una falta al equipo del jugador sancionado.

El programa detecta las siguientes inconsistencias y las escribe en inconsistencias.txt:
- Jugador fantasma: jugador que realiza una acción sin estar en cancha (no alineado ni ingresado por cambio).
- Salto temporal: evento con minuto menor al último registrado.
- Minuto fuera de rango: evento con minuto mayor al tiempo total del partido (90' + tiempo extra).
- Inconsistencia de equipo: gol anotado por un jugador que no pertenece al equipo que anota.
- Inconsistencia de posesión: acción (pase, tiro, gol) realizada sin que el equipo tenga la posesión.

El reporte final por terminal incluye marcador, porcentaje de posesión (con minutos), faltas por equipo, tarjetas por jugador y cantidad de errores de transmisión detectados.

### Consideraciones adicionales:

- El programa solo procesa caracteres del alfabeto español (a-z, áéíóú, ñ). Nombres con caracteres de otros idiomas (como ö, ü, å, ø, ç) no serán reconocidos y serán tratados como ruido. (Aclarado por el ayudante corrector)
- Los minutos pueden usar comilla simple recta (') o curva (’), el programa reconoce ambos formatos.
- El tiempo extra se suma automáticamente al tiempo base de 90 minutos. 
- Las líneas que no coincidan con ningún patrón válido son ignoradas (considerada como ruido del relato).

