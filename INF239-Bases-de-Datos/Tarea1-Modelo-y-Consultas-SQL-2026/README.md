# SaludUSM · Modelo relacional y consultas SQL

**Ramo:** INF239 Bases de Datos (UTFSM) · **Año:** 2026

Diseño e implementación de la base de datos de una red de salud ficticia (*SaludUSM*): pacientes, médicos,
especialidades, centros médicos, citas y atenciones.

## Qué contiene

| Archivo | Descripción |
|---|---|
| `creacion_salud_usm.sql` | Creación de las 13 tablas, con claves primarias, foráneas y restricciones. |
| `poblamiento_salud_usm.sql` | Datos de prueba para poblar el modelo. |
| `consultas_salud_usm.sql` | Consultas que responden preguntas del negocio. |
| `Parte_3_bddfisica.png` | Diagrama del modelo físico. |
| `Consultas de la 1 a la 10c.pdf` | Resultados de las consultas. |

## Ejemplos de preguntas que responden las consultas

- ¿Qué médicos tienen más de 10 citas agendadas, ordenados por carga?
- ¿En qué centros la inasistencia supera el 15 % de las citas?
- ¿Cuáles son los diagnósticos más frecuentes?
- ¿Qué especialidades tiene cada médico, en una sola columna?

Las consultas usan `JOIN`, `GROUP BY`, `HAVING`, `EXISTS` y agregación de texto.

## Cómo ejecutarlo

Con PostgreSQL instalado:

```bash
psql -d salud_usm -f creacion_salud_usm.sql
psql -d salud_usm -f poblamiento_salud_usm.sql
psql -d salud_usm -f consultas_salud_usm.sql
```

La versión web de este mismo sistema (PHP + MySQL) está en
[`../Tarea2-SaludUSM-Web-PHP-MySQL-2026`](../Tarea2-SaludUSM-Web-PHP-MySQL-2026).
