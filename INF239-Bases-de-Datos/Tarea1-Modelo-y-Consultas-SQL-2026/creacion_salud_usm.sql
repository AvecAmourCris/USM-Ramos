CREATE TABLE Prevision (
    ID_Prevision SERIAL PRIMARY KEY,
    Nombre VARCHAR(50) NOT NULL UNIQUE
);

CREATE TABLE Especialidad (
    ID_Especialidad SERIAL PRIMARY KEY,
    Nombre VARCHAR(100) NOT NULL UNIQUE
);

CREATE TABLE Estado_Cita (
    ID_Estado_Cita SERIAL PRIMARY KEY,
    Nombre VARCHAR(50) NOT NULL UNIQUE
);

CREATE TABLE Centro_Medico (
    Codigo_Centro VARCHAR(20) PRIMARY KEY,
    Nombre VARCHAR(100) NOT NULL,
    Comuna VARCHAR(50) NOT NULL,
    Region VARCHAR(50) NOT NULL
);

CREATE TABLE Medico (
    RUT_Medico VARCHAR(12) PRIMARY KEY,
    Nombre_Completo VARCHAR(150) NOT NULL,
    Email_Institucional VARCHAR(100) NOT NULL UNIQUE
);

CREATE TABLE Paciente (
    RUT_Paciente VARCHAR(12) PRIMARY KEY,
    Nombre_Completo VARCHAR(150) NOT NULL,
    Fecha_Nacimiento DATE NOT NULL,
    Sexo VARCHAR(15) NOT NULL,
    Telefono_Opcional VARCHAR(20),
    Comuna_Residencia VARCHAR(50) NOT NULL,
    ID_Prevision INT NOT NULL REFERENCES Prevision(ID_Prevision)
);

CREATE TABLE Diagnostico (
    Codigo_CIE10 VARCHAR(10) PRIMARY KEY,
    Descripcion VARCHAR(255) NOT NULL
);

CREATE TABLE Medico_Centro (
    RUT_Medico VARCHAR(12) NOT NULL REFERENCES Medico(RUT_Medico) ON DELETE CASCADE,
    Codigo_Centro VARCHAR(20) NOT NULL REFERENCES Centro_Medico(Codigo_Centro) ON DELETE CASCADE,
    PRIMARY KEY (RUT_Medico, Codigo_Centro)
);

CREATE TABLE Medico_Especialidad (
    RUT_Medico VARCHAR(12) NOT NULL REFERENCES Medico(RUT_Medico) ON DELETE CASCADE,
    ID_Especialidad INT NOT NULL REFERENCES Especialidad(ID_Especialidad) ON DELETE CASCADE,
    PRIMARY KEY (RUT_Medico, ID_Especialidad)
);

CREATE TABLE Cita (
    ID_Cita SERIAL PRIMARY KEY,
    Fecha_Hora TIMESTAMP NOT NULL,
    RUT_Paciente VARCHAR(12) NOT NULL REFERENCES Paciente(RUT_Paciente) ON DELETE CASCADE,
    RUT_Medico VARCHAR(12) NOT NULL REFERENCES Medico(RUT_Medico),
    Codigo_Centro VARCHAR(20) NOT NULL REFERENCES Centro_Medico(Codigo_Centro),
    ID_Especialidad INT NOT NULL REFERENCES Especialidad(ID_Especialidad),
    ID_Estado_Cita INT NOT NULL REFERENCES Estado_Cita(ID_Estado_Cita)
);

CREATE TABLE Atencion (
    ID_Atencion SERIAL PRIMARY KEY,
    Motivo_Consulta VARCHAR(500) NOT NULL,
    Observaciones_Clinicas TEXT NOT NULL,
    ID_Cita INT NOT NULL UNIQUE REFERENCES Cita(ID_Cita) ON DELETE CASCADE
);

CREATE TABLE Atencion_Diagnostico (
    ID_Atencion INT NOT NULL REFERENCES Atencion(ID_Atencion) ON DELETE CASCADE,
    Codigo_CIE10 VARCHAR(10) NOT NULL REFERENCES Diagnostico(Codigo_CIE10) ON DELETE CASCADE,
    PRIMARY KEY (ID_Atencion, Codigo_CIE10)
);

CREATE TABLE Receta (
    ID_Receta SERIAL PRIMARY KEY,
    Medicamento VARCHAR(100) NOT NULL,
    Dosis VARCHAR(255) NOT NULL,
    Dias_Tratamiento INT NOT NULL,
    ID_Atencion INT NOT NULL REFERENCES Atencion(ID_Atencion) ON DELETE CASCADE
);

INSERT INTO Prevision (Nombre) VALUES ('Fonasa'), ('Isapre'), ('Particular');

INSERT INTO Estado_Cita (Nombre) VALUES ('Reservada'), ('Confirmada'), ('Atendida'), ('No Asistió'), ('Cancelada');

INSERT INTO Especialidad (Nombre) VALUES 
    ('Medicina General'), 
    ('Medicina Interna'), 
    ('Pediatría'), 
    ('Cirugía General'), 
    ('Obstetricia y Ginecología'), 
    ('Psiquiatría Adultos'), 
    ('Psiquiatría Pediátrica y de la Adolescencia'),
    ('Cardiología'), 
    ('Dermatología'), 
    ('Neurología Adultos'), 
    ('Neurología Pediátrica'),
    ('Oftalmología'), 
    ('Otorrinolaringología'), 
    ('Traumatología y Ortopedia'), 
    ('Urología'),
    ('Anestesiología'), 
    ('Medicina Familiar'), 
    ('Oncología Médica'), 
    ('Endocrinología Adultos'),
    ('Gastroenterología Adultos'), 
    ('Nefrología Adultos'), 
    ('Reumatología'), 
    ('Geriatría'),
    ('Infectología'), 
    ('Inmunología'), 
    ('Medicina Intensiva Adultos'), 
    ('Enfermedades Respiratorias Adultos'),
    ('Anatomía Patológica'), 
    ('Radiología'), 
    ('Cirugía Pediátrica'), 
    ('Cirugía Plástica y Reparadora'),
    ('Neurocirugía'),
    ('Cirugía Cardiovascular'),
    ('Cirugía de Tórax'),
    ('Medicina de Urgencia');