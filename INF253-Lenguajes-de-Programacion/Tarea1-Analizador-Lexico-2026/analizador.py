import re

digito=r"[0-9]"
letra_min=r"[a-záéíóúñ]"
letra_may=r"[A-ZÁÉÍÓÚÑ]"
letra=rf"(?:{letra_min}|{letra_may})"
palabra=rf"(?:{letra}(?:{letra}|{digito})*)"
puntuacion=r"[.,!¡?¿'\"\-]"
frase_variable=r"[^\[\]\n]*?"
jugador=rf"{letra_may}(?:{letra}|{letra_may})*"
equipo=rf"{letra_may}(?:{letra}|{letra_may})*"
minuto=rf"\[({digito}+)[’']\]"
tiempo_extra=rf"\[MINUTOS EXTRA\][ ]\+({digito}+)[’']"
espacios=r"[ ]*"

accion_pase=rf"{espacios}(?:pase|toca){espacios}"
accion_tiro=rf"{espacios}(?:dispara|remata|patea){espacios}"
accion_robo=rf"{espacios}(?:roba|recupera|domina){espacios}"
accion_falta=rf"{espacios}(?:entrada|falta|derriba){espacios}"
grito_gol=r"(?:[Gg]o+l(?:azo)?)"

patron_alineacion=rf"^\[ALINEACION\][ ]El[ ]equipo[ ]({equipo})[ ]sale[ ]a[ ]la[ ]cancha[ ]con:[ ]({frase_variable})$"
patron_inicio=rf"^\[0[’']\]{frase_variable}({jugador})$"
patron_pase=rf"^{minuto}{espacios}({jugador}){accion_pase}({jugador})$"
patron_tiro=rf"^{minuto}{espacios}({jugador}){accion_tiro}{frase_variable}$"
patron_robo=rf"^{minuto}{espacios}({jugador}){accion_robo}{frase_variable}$"
patron_falta=rf"^{minuto}{espacios}({jugador}){accion_falta}{frase_variable}({jugador})$"
patron_gol=rf"^{minuto}{frase_variable}{grito_gol}[ ]de[ ]({jugador}){frase_variable}para[ ]({equipo})!$"
patron_tarjeta=rf"^\[(TARJETA AMARILLA|TARJETA ROJA)\].*({jugador})[^A-Z]*$"
patron_cambio=rf"^\[CAMBIO\].*({jugador}).*({jugador})[^A-Z]*$"
patron_tiempo_extra=rf"^{tiempo_extra}$"

def procesar_partido():

    archivo=open("relator.txt","r",encoding="utf-8-sig")
    lineas=[]
    for linea in archivo:
        lineas.append(linea.strip())
    archivo.close()
    lineas=[l for l in lineas if l]
    tiempo_extra_total=0
    for linea in lineas:
        coincide_extra=re.match(patron_tiempo_extra,linea)
        if coincide_extra:
            tiempo_extra_total=int(coincide_extra.group(1))
            break
    tiempo_total_partido=90+tiempo_extra_total

    marcador={}
    equipo_de_jugador={}
    estadisticas={}
    tarjetas_por_jugador={}
    lista_inconsistencias=[]
    ultimo_minuto_valido=0
    equipo_con_posesion=None
    jugador_con_balon=None

    regex_alin=re.compile(patron_alineacion)
    regex_inicio=re.compile(patron_inicio)
    regex_pase=re.compile(patron_pase)
    regex_tiro=re.compile(patron_tiro)
    regex_robo=re.compile(patron_robo)
    regex_falta=re.compile(patron_falta)
    regex_gol=re.compile(patron_gol)
    regex_tarjeta=re.compile(patron_tarjeta)
    regex_cambio=re.compile(patron_cambio)

    for linea in lineas:

        coincide_alin=regex_alin.match(linea)
        if coincide_alin:
            nombre_equipo=coincide_alin.group(1)
            if nombre_equipo not in marcador:
                marcador[nombre_equipo]=0
                estadisticas[nombre_equipo]={"pases":0,"tiros":0,"robos":0,"faltas":0,"amarillas":0,"rojas":0,"minutos_posesion":0}
            cadena_jugadores=coincide_alin.group(2)
            lista_nombres=re.split(rf",[ ]*|[ ]+y[ ]+",cadena_jugadores)
            for nombre in lista_nombres:
                nombre_limpio=nombre.strip()
                if nombre_limpio:
                    equipo_de_jugador[nombre_limpio]=nombre_equipo
            continue

        coincide_inicio=regex_inicio.match(linea)
        if coincide_inicio:
            jugador_saque=coincide_inicio.group(1)
            if jugador_saque in equipo_de_jugador:
                jugador_con_balon=jugador_saque
                equipo_con_posesion=equipo_de_jugador[jugador_saque]
            else:
                texto_error=f"ERROR: Jugador Desconocido.\nLínea: \"{linea}\"\nMotivo: '{jugador_saque}' no pertenece a ninguna alineación.\n\n"
                lista_inconsistencias.append((0,texto_error))
            continue
    
        coincide_cambio=regex_cambio.match(linea)
        if coincide_cambio:
            sale=coincide_cambio.group(1)
            entra=coincide_cambio.group(2)
            if sale in equipo_de_jugador:
                eq=equipo_de_jugador[sale]
                del equipo_de_jugador[sale]
                equipo_de_jugador[entra]=eq
            else:
                texto_error=f"ERROR: Jugador Desconocido.\nLínea: \"{linea}\"\nMotivo: El jugador saliente '{sale}' no estaba en cancha.\n\n"
                lista_inconsistencias.append((ultimo_minuto_valido,texto_error))
            continue

        coincide_tarjeta=regex_tarjeta.match(linea)
        if coincide_tarjeta:
            tipo_tarjeta=coincide_tarjeta.group(1)
            jug_sancionado=coincide_tarjeta.group(2)
            if jug_sancionado in equipo_de_jugador:
                eq=equipo_de_jugador[jug_sancionado]
                tipo=tipo_tarjeta.replace("TARJETA ","").capitalize()
                if jug_sancionado not in tarjetas_por_jugador:
                    tarjetas_por_jugador[jug_sancionado]=[]
                tarjetas_por_jugador[jug_sancionado].append((eq,tipo))
                estadisticas[eq]["faltas"]+=1
                if tipo_tarjeta=="TARJETA AMARILLA":
                    estadisticas[eq]["amarillas"]+=1
                else:
                    estadisticas[eq]["rojas"]+=1
                    del equipo_de_jugador[jug_sancionado]
            else:
                texto_error=f"ERROR: Jugador Desconocido.\nLínea: \"{linea}\"\nMotivo: '{jug_sancionado}' no está en la cancha.\n\n"
                lista_inconsistencias.append((ultimo_minuto_valido,texto_error))
            continue

        coincide_pase=regex_pase.match(linea)
        if coincide_pase:
            min_act=int(coincide_pase.group(1))
            origen=coincide_pase.group(2)
            destino=coincide_pase.group(3)
            hay_error=False
            if min_act>tiempo_total_partido:
                texto_error=f"ERROR: Minuto fuera de rango.\nLínea: \"{linea}\"\nMotivo: El minuto {min_act}' excede el tiempo total del partido ({tiempo_total_partido}').\n\n"
                lista_inconsistencias.append((min_act,texto_error))
                hay_error=True
            if min_act<ultimo_minuto_valido:
                texto_error=f"ERROR: Salto Temporal.\nLínea: \"{linea}\"\nMotivo: Minuto {min_act}' menor al último registrado ({ultimo_minuto_valido}').\n\n"
                lista_inconsistencias.append((min_act,texto_error))
                hay_error=True
            if origen not in equipo_de_jugador:
                texto_error=f"ERROR: Jugador Desconocido.\nLínea: \"{linea}\"\nMotivo: '{origen}' no está registrado en cancha.\n\n"
                lista_inconsistencias.append((min_act,texto_error))
                hay_error=True
            if destino not in equipo_de_jugador:
                texto_error=f"ERROR: Jugador Desconocido.\nLínea: \"{linea}\"\nMotivo: '{destino}' no está registrado en cancha.\n\n"
                lista_inconsistencias.append((min_act,texto_error))
                hay_error=True
            if origen in equipo_de_jugador and destino in equipo_de_jugador:
                if equipo_de_jugador[origen]!=equipo_de_jugador[destino]:
                    texto_error=f"ERROR: Inconsistencia de Pase.\nLínea: \"{linea}\"\nMotivo: No se puede realizar un pase a un jugador rival.\n\n"
                    lista_inconsistencias.append((min_act,texto_error))
                    hay_error=True
                elif equipo_con_posesion!=equipo_de_jugador[origen]:
                    texto_error=f"ERROR: Inconsistencia de Posesión.\nLínea: \"{linea}\"\nMotivo: {equipo_de_jugador[origen]} no tiene la posesión para pasar el balón.\n\n"
                    lista_inconsistencias.append((min_act,texto_error))
                    hay_error=True
            if not hay_error:
                delta=min_act-ultimo_minuto_valido
                if equipo_con_posesion:
                    estadisticas[equipo_con_posesion]["minutos_posesion"]+=delta
                ultimo_minuto_valido=min_act
                equipo_con_posesion=equipo_de_jugador[destino]
                jugador_con_balon=destino
                estadisticas[equipo_con_posesion]["pases"]+=1
            continue
        
        coincide_tiro=regex_tiro.match(linea)
        if coincide_tiro:
            min_act=int(coincide_tiro.group(1))
            jug_tiro=coincide_tiro.group(2)
            hay_error=False
            if min_act>tiempo_total_partido:
                texto_error=f"ERROR: Minuto fuera de rango.\nLínea: \"{linea}\"\nMotivo: El minuto {min_act}' excede el tiempo total del partido ({tiempo_total_partido}').\n\n"
                lista_inconsistencias.append((min_act,texto_error))
                hay_error=True
            if min_act<ultimo_minuto_valido:
                texto_error=f"ERROR: Salto Temporal.\nLínea: \"{linea}\"\nMotivo: Minuto {min_act}' menor al último registrado.\n\n"
                lista_inconsistencias.append((min_act,texto_error))
                hay_error=True
            if jug_tiro not in equipo_de_jugador:
                texto_error=f"ERROR: Jugador Desconocido.\nLínea: \"{linea}\"\nMotivo: '{jug_tiro}' no está en cancha.\n\n"
                lista_inconsistencias.append((min_act,texto_error))
                hay_error=True
            elif equipo_con_posesion!=equipo_de_jugador[jug_tiro]:
                texto_error=f"ERROR: Inconsistencia de Posesión.\nLínea: \"{linea}\"\nMotivo: {equipo_de_jugador[jug_tiro]} no puede disparar sin posesión previa.\n\n"
                lista_inconsistencias.append((min_act,texto_error))
                hay_error=True
            if not hay_error:
                delta=min_act-ultimo_minuto_valido
                if equipo_con_posesion:
                    estadisticas[equipo_con_posesion]["minutos_posesion"]+=delta
                ultimo_minuto_valido=min_act
                estadisticas[equipo_de_jugador[jug_tiro]]["tiros"]+=1
            continue

        coincide_robo=regex_robo.match(linea)
        if coincide_robo:
            min_act=int(coincide_robo.group(1))
            jug_robo=coincide_robo.group(2)
            hay_error=False
            if min_act>tiempo_total_partido:
                texto_error=f"ERROR: Minuto fuera de rango.\nLínea: \"{linea}\"\nMotivo: El minuto {min_act}' excede el tiempo total del partido ({tiempo_total_partido}').\n\n"
                lista_inconsistencias.append((min_act,texto_error))
                hay_error=True
            if min_act<ultimo_minuto_valido:
                texto_error=f"ERROR: Salto Temporal.\nLínea: \"{linea}\"\nMotivo: Minuto {min_act}' menor al último registrado.\n\n"
                lista_inconsistencias.append((min_act,texto_error))
                hay_error=True
            if jug_robo not in equipo_de_jugador:
                texto_error=f"ERROR: Jugador Desconocido.\nLínea: \"{linea}\"\nMotivo: '{jug_robo}' no está en cancha.\n\n"
                lista_inconsistencias.append((min_act,texto_error))
                hay_error=True
            if not hay_error:
                delta=min_act-ultimo_minuto_valido
                if equipo_con_posesion:
                    estadisticas[equipo_con_posesion]["minutos_posesion"]+=delta
                ultimo_minuto_valido=min_act
                equipo_con_posesion=equipo_de_jugador[jug_robo]
                jugador_con_balon=jug_robo
                estadisticas[equipo_con_posesion]["robos"]+=1
            continue

        coincide_falta=regex_falta.match(linea)
        if coincide_falta:
            min_act=int(coincide_falta.group(1))
            infractor=coincide_falta.group(2)
            recibe_falta=coincide_falta.group(3)
            hay_error=False
            if min_act>tiempo_total_partido:
                texto_error=f"ERROR: Minuto fuera de rango.\nLínea: \"{linea}\"\nMotivo: El minuto {min_act}' excede el tiempo total del partido ({tiempo_total_partido}').\n\n"
                lista_inconsistencias.append((min_act,texto_error))
                hay_error=True
            if min_act<ultimo_minuto_valido:
                texto_error=f"ERROR: Salto Temporal.\nLínea: \"{linea}\"\nMotivo: Minuto {min_act}' menor al último registrado.\n\n"
                lista_inconsistencias.append((min_act,texto_error))
                hay_error=True
            if infractor not in equipo_de_jugador:
                texto_error=f"ERROR: Jugador Desconocido.\nLínea: \"{linea}\"\nMotivo: '{infractor}' no está registrado en cancha.\n\n"
                lista_inconsistencias.append((min_act,texto_error))
                hay_error=True
            if recibe_falta not in equipo_de_jugador:
                texto_error=f"ERROR: Jugador Desconocido.\nLínea: \"{linea}\"\nMotivo: '{recibe_falta}' no está registrado en cancha.\n\n"
                lista_inconsistencias.append((min_act,texto_error))
                hay_error=True
            if not hay_error:
                delta=min_act-ultimo_minuto_valido
                if equipo_con_posesion:
                    estadisticas[equipo_con_posesion]["minutos_posesion"]+=delta
                ultimo_minuto_valido=min_act
                estadisticas[equipo_de_jugador[infractor]]["faltas"]+=1
                equipo_con_posesion=equipo_de_jugador[recibe_falta]
                jugador_con_balon=recibe_falta
            continue

        coincide_gol=regex_gol.match(linea)
        if coincide_gol:
            min_act=int(coincide_gol.group(1))
            anotador=coincide_gol.group(2)
            eq_anota=coincide_gol.group(3)
            hay_error=False
            if min_act>tiempo_total_partido:
                texto_error=f"ERROR: Minuto fuera de rango.\nLínea: \"{linea}\"\nMotivo: El minuto {min_act}' excede el tiempo total del partido ({tiempo_total_partido}').\n\n"
                lista_inconsistencias.append((min_act,texto_error))
                hay_error=True
            if min_act<ultimo_minuto_valido:
                texto_error=f"ERROR: Salto Temporal.\nLínea: \"{linea}\"\nMotivo: Minuto {min_act}' menor al último registrado.\n\n"
                lista_inconsistencias.append((min_act,texto_error))
                hay_error=True
            if anotador not in equipo_de_jugador:
                texto_error=f"ERROR: Jugador Desconocido.\nLínea: \"{linea}\"\nMotivo: '{anotador}' no pertenece a ninguna alineación.\n\n"
                lista_inconsistencias.append((min_act,texto_error))
                hay_error=True
            if anotador in equipo_de_jugador and equipo_de_jugador[anotador]!=eq_anota:
                texto_error=f"ERROR: Inconsistencia de Equipo.\nLínea: \"{linea}\"\nMotivo: '{anotador}' no pertenece a {eq_anota}.\n\n"
                lista_inconsistencias.append((min_act,texto_error))
                hay_error=True
            if anotador in equipo_de_jugador and equipo_con_posesion!=eq_anota:
                texto_error=f"ERROR: Inconsistencia de Posesión.\nLínea: \"{linea}\"\nMotivo: {eq_anota} no poseía el balón antes de anotar.\n\n"
                lista_inconsistencias.append((min_act,texto_error))
                hay_error=True
            if not hay_error:
                delta=min_act-ultimo_minuto_valido
                if equipo_con_posesion:
                    estadisticas[equipo_con_posesion]["minutos_posesion"]+=delta
                ultimo_minuto_valido=min_act
                marcador[eq_anota]+=1
                estadisticas[eq_anota]["tiros"]+=1
                equipos=list(marcador.keys())
                if len(equipos)==2:
                    eq1,eq2=equipos[0],equipos[1]
                    equipo_que_recibe=eq2 if eq_anota==eq1 else eq1
                    equipo_con_posesion=equipo_que_recibe
                    jugador_con_balon=None
            continue

    f_incons=open("inconsistencias.txt","w",encoding="utf-8")
    lista_inconsistencias.sort(key=lambda x:x[0])
    for _,texto in lista_inconsistencias:
        f_incons.write(texto)
    f_incons.close()
    equipos_lista=list(marcador.keys())
    if len(equipos_lista)>=2:
        eq1,eq2=equipos_lista[0],equipos_lista[1]
        tiempo_total_efectivo=max(ultimo_minuto_valido,90+tiempo_extra_total)
        pos_total=estadisticas[eq1]["minutos_posesion"]+estadisticas[eq2]["minutos_posesion"]
        if pos_total>0:
            porc_eq1=round((estadisticas[eq1]["minutos_posesion"]/pos_total)*100,1)
            porc_eq2=round((estadisticas[eq2]["minutos_posesion"]/pos_total)*100,1)
        else:
            porc_eq1=porc_eq2=50.0
        print("=== REPORTE DEL PARTIDO ===\n")
        print(f"MARCADOR FINAL: {eq1} {marcador[eq1]} - {marcador[eq2]} {eq2}\n")
        print("ESTADISTICAS DE POSESION:")
        print(f"- {eq1}: {porc_eq1}% ({estadisticas[eq1]['minutos_posesion']} minutos)")
        print(f"- {eq2}: {porc_eq2}% ({estadisticas[eq2]['minutos_posesion']} minutos)")
        print(f"*(Cálculo basado en un total de {tiempo_total_efectivo} minutos)*\n")
        print("ESTADISTICAS DISCIPLINARIAS:")
        print("- Faltas cometidas:")
        print(f"  * {eq1}: {estadisticas[eq1]['faltas']}")
        print(f"  * {eq2}: {estadisticas[eq2]['faltas']}")
        print("- Tarjetas:")
        if tarjetas_por_jugador:
            for jug,tarjetas in tarjetas_por_jugador.items():
                tipos=", ".join([tipo for _,tipo in tarjetas])
                equipo=tarjetas[0][0]
                print(f"  * {jug} ({equipo}): {tipos}")
        else:
            print("  * No hubo tarjetas")
        print()
        print(f"ERRORES DE TRANSMISION DETECTADOS: {len(lista_inconsistencias)}")
    else:
        print("No se encontraron suficientes equipos para generar el reporte.")

    procesar_partido()