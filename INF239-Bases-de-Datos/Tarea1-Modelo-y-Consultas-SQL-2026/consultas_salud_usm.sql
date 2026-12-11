-- ============================================================
-- CONSULTAS :)
-- ============================================================

-- 1. Listado de pacientes.
-- Pregunta que responde: ¿Cuáles son los pacientes con previsión Isapre, y cuál es su RUT, previsión y comuna, ordenados alfabéticamente por nombre?
SELECT
    p.RUT_Paciente,
    p.Nombre_Completo,
    pr.Nombre AS Prevision,
    p.Comuna_Residencia
FROM Paciente p
JOIN Prevision pr ON pr.ID_Prevision = p.ID_Prevision
WHERE pr.Nombre = 'Isapre'
ORDER BY p.Nombre_Completo ASC;


-- 2. Directorio de médicos por especialidad.
-- Pregunta que responde: ¿Qué especialidades posee cada médico, mostradas en una sola columna concatenadas y separadas por " | "?
SELECT
    m.Nombre_Completo AS Medico,
    STRING_AGG(e.Nombre, ' | ' ORDER BY e.Nombre) AS Especialidades
FROM Medico m
JOIN Medico_Especialidad me ON me.RUT_Medico = m.RUT_Medico
JOIN Especialidad e ON e.ID_Especialidad = me.ID_Especialidad
GROUP BY m.RUT_Medico, m.Nombre_Completo
ORDER BY m.Nombre_Completo;


-- 3. Carga de citas por médico.
-- Pregunta que responde: ¿Qué médicos tienen más de 10 citas agendadas (en cualquier estado) y cuántas citas tiene cada uno, de mayor a menor carga?
SELECT
    m.Nombre_Completo AS Medico,
    COUNT(c.ID_Cita) AS Total_Citas
FROM Medico m
JOIN Cita c ON c.RUT_Medico = m.RUT_Medico
GROUP BY m.RUT_Medico, m.Nombre_Completo
HAVING COUNT(c.ID_Cita) > 10
ORDER BY Total_Citas DESC;


-- 4. Tasa de inasistencia por centro.
-- Pregunta que responde: ¿En qué centros médicos la proporción de citas "No Asistió" supera el 15% del total de citas de ese centro?
SELECT
    cm.Nombre AS Centro,
    COUNT(c.ID_Cita) AS Total_Citas,
    COUNT(*) FILTER (WHERE ec.Nombre = 'No Asistió') AS Citas_No_Asistio,
    ROUND(
        100.0 * COUNT(*) FILTER (WHERE ec.Nombre = 'No Asistió') / COUNT(c.ID_Cita),
        2
    ) AS Porcentaje_Inasistencia
FROM Centro_Medico cm
JOIN Cita c ON c.Codigo_Centro = cm.Codigo_Centro
JOIN Estado_Cita ec ON ec.ID_Estado_Cita = c.ID_Estado_Cita
GROUP BY cm.Codigo_Centro, cm.Nombre
HAVING 100.0 * COUNT(*) FILTER (WHERE ec.Nombre = 'No Asistió') / COUNT(c.ID_Cita) > 15
ORDER BY Porcentaje_Inasistencia DESC;


-- 5. Diagnósticos más frecuentes.
-- Pregunta que responde: ¿Cuáles diagnósticos aparecen en 5 o más atenciones distintas, y cuántas veces se registró cada uno, de mayor a menor frecuencia?
SELECT
    dg.Codigo_CIE10,
    dg.Descripcion,
    COUNT(DISTINCT ad.ID_Atencion) AS Cantidad_Atenciones
FROM Diagnostico dg
JOIN Atencion_Diagnostico ad ON ad.Codigo_CIE10 = dg.Codigo_CIE10
GROUP BY dg.Codigo_CIE10, dg.Descripcion
HAVING COUNT(DISTINCT ad.ID_Atencion) >= 5
ORDER BY Cantidad_Atenciones DESC;


-- 6. Pacientes multi-especialidad.
-- Pregunta que responde: ¿Qué pacientes han sido atendidos (citas en estadO "Atendida") en 3 o más especialidades diferentes, y en cuántas?
SELECT
    p.Nombre_Completo AS Paciente,
    COUNT(DISTINCT c.ID_Especialidad) AS Cantidad_Especialidades
FROM Paciente p
JOIN Cita c ON c.RUT_Paciente = p.RUT_Paciente
JOIN Estado_Cita ec ON ec.ID_Estado_Cita = c.ID_Estado_Cita
WHERE ec.Nombre = 'Atendida'
GROUP BY p.RUT_Paciente, p.Nombre_Completo
HAVING COUNT(DISTINCT c.ID_Especialidad) >= 3
ORDER BY Cantidad_Especialidades DESC;


-- 7. Médicos sin inasistencias.
-- Pregunta que responde: ¿Qué médicos tienen al menos una cita agendadO pero ninguna de sus citas quedó en estado "No Asistió"?
SELECT
    m.Nombre_Completo AS Medico
FROM Medico m
JOIN Cita c ON c.RUT_Medico = m.RUT_Medico
GROUP BY m.RUT_Medico, m.Nombre_Completo
HAVING COUNT(*) FILTER (WHERE EXISTS (
        SELECT 1 FROM Estado_Cita ec
        WHERE ec.ID_Estado_Cita = c.ID_Estado_Cita AND ec.Nombre = 'No Asistió'
    )) = 0
ORDER BY m.Nombre_Completo;


-- 8. Ranking de medicamentos por especialidad.
-- Pregunta que responde: dada una especialidad (ej. Pediatría), ¿cuáles son los 5 medicamentos más recetados en atenciones de esa especialidad y cuántas veces se recetó cada uno?
SELECT
    r.Medicamento,
    COUNT(*) AS Cantidad_Recetas
FROM Receta r
JOIN Atencion a ON a.ID_Atencion = r.ID_Atencion
JOIN Cita c ON c.ID_Cita = a.ID_Cita
JOIN Especialidad e ON e.ID_Especialidad = c.ID_Especialidad
WHERE e.Nombre = 'Pediatría'   -- <-- parámetro: cambiar por la especialidad deseada
GROUP BY r.Medicamento
ORDER BY Cantidad_Recetas DESC
LIMIT 5;


-- 9. Edad promedio de pacientes por diagnóstico.
-- Pregunta que responde: ¿cuál es la edad promedio de los pacientes que han recibido cada diagnóstico, mostrando solo aquellos cuyo promedio supera los 40 años?
SELECT
    dg.Codigo_CIE10,
    dg.Descripcion,
    ROUND(AVG(
        DATE_PART('year', AGE(CURRENT_DATE, p.Fecha_Nacimiento))
    )::numeric, 1) AS Edad_Promedio
FROM Diagnostico dg
JOIN Atencion_Diagnostico ad ON ad.Codigo_CIE10 = dg.Codigo_CIE10
JOIN Atencion a ON a.ID_Atencion = ad.ID_Atencion
JOIN Cita c ON c.ID_Cita = a.ID_Cita
JOIN Paciente p ON p.RUT_Paciente = c.RUT_Paciente
GROUP BY dg.Codigo_CIE10, dg.Descripcion
HAVING AVG(DATE_PART('year', AGE(CURRENT_DATE, p.Fecha_Nacimiento))) > 40
ORDER BY Edad_Promedio DESC;

-- 10. Actualización de citas vencidas.
-- Pregunta que responde / acción que realiza: pasar a estado "Cancelada" todas las citas que sigan "Reservada" o "Confirmada" cuya fecha ya pasó

-- (a) Consulta de validación ANTES del update: muestra las citas que serán afectadas
SELECT c.ID_Cita, c.Fecha_Hora, ec.Nombre AS Estado_Actual
FROM Cita c
JOIN Estado_Cita ec ON ec.ID_Estado_Cita = c.ID_Estado_Cita
WHERE ec.Nombre IN ('Reservada', 'Confirmada')
  AND c.Fecha_Hora < CURRENT_TIMESTAMP
ORDER BY c.Fecha_Hora;

-- (b) UPDATE
UPDATE Cita
SET ID_Estado_Cita = (SELECT ID_Estado_Cita FROM Estado_Cita WHERE Nombre = 'Cancelada')
WHERE ID_Estado_Cita IN (
        SELECT ID_Estado_Cita FROM Estado_Cita WHERE Nombre IN ('Reservada', 'Confirmada')
      )
  AND Fecha_Hora < CURRENT_TIMESTAMP;

-- (c) Consulta de validación DESPUÉS del update: debe retornar 0 filas
SELECT c.ID_Cita, c.Fecha_Hora, ec.Nombre AS Estado_Actual
FROM Cita c
JOIN Estado_Cita ec ON ec.ID_Estado_Cita = c.ID_Estado_Cita
WHERE ec.Nombre IN ('Reservada', 'Confirmada')
  AND c.Fecha_Hora < CURRENT_TIMESTAMP;