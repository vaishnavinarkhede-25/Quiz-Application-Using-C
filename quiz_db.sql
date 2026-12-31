
-- ==========================================
-- QUIZ APPLICATION DATABASE
-- Database Name: quiz_db
-- ==========================================

CREATE DATABASE IF NOT EXISTS quiz_db;

USE quiz_db;

-- ==========================================
-- TABLE 1: USERS
-- ==========================================

CREATE TABLE IF NOT EXISTS users (
    user_id INT AUTO_INCREMENT PRIMARY KEY,
    username VARCHAR(100) NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- ==========================================
-- TABLE 2: CATEGORIES
-- ==========================================

CREATE TABLE IF NOT EXISTS categories (
    category_id INT AUTO_INCREMENT PRIMARY KEY,
    category_name VARCHAR(100) NOT NULL UNIQUE
);

-- ==========================================
-- TABLE 3: QUESTIONS
-- ==========================================

CREATE TABLE IF NOT EXISTS questions (
    question_id INT AUTO_INCREMENT PRIMARY KEY,
    category_id INT NOT NULL,
    question_text TEXT NOT NULL,
    option_a VARCHAR(255) NOT NULL,
    option_b VARCHAR(255) NOT NULL,
    option_c VARCHAR(255) NOT NULL,
    option_d VARCHAR(255) NOT NULL,
    correct_answer CHAR(1) NOT NULL,
    FOREIGN KEY (category_id)
        REFERENCES categories(category_id)
);

-- ==========================================
-- TABLE 4: RESULTS
-- ==========================================

CREATE TABLE IF NOT EXISTS results (
    result_id INT AUTO_INCREMENT PRIMARY KEY,
    player_name VARCHAR(100) NOT NULL,
    category_id INT NOT NULL,
    total_questions INT NOT NULL,
    correct_answers INT NOT NULL,
    wrong_answers INT NOT NULL,
    score INT NOT NULL,
    percentage DECIMAL(5,2),
    attempted_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (category_id)
        REFERENCES categories(category_id)
);

-- ==========================================
-- INSERT CATEGORIES
-- ==========================================

INSERT IGNORE INTO categories (category_name)
VALUES
('C Programming'),
('DBMS'),
('Python'),
('General Knowledge');

-- ==========================================
-- SAMPLE QUESTIONS
-- ==========================================

INSERT INTO questions
(category_id, question_text, option_a, option_b,
 option_c, option_d, correct_answer)
VALUES

-- C PROGRAMMING

(1, 'Which function is used to print output in C?',
 'scanf()', 'printf()', 'getchar()', 'puts()', 'B'),

(1, 'Which symbol is used to end a statement in C?',
 ':', '.', ';', ',', 'C'),

(1, 'Which header file is required for printf()?',
 'stdlib.h', 'string.h', 'stdio.h', 'math.h', 'C'),

(1, 'Which data type stores an integer?',
 'float', 'char', 'int', 'double', 'C'),

(1, 'Which loop executes at least once?',
 'for', 'while', 'do-while', 'None', 'C'),

-- DBMS

(2, 'What does DBMS stand for?',
 'Database Management System',
 'Data Backup Management System',
 'Digital Base Management System',
 'Database Machine System', 'A'),

(2, 'Which language is used to manage relational databases?',
 'HTML', 'SQL', 'CSS', 'C++', 'B'),

(2, 'Which key uniquely identifies a record?',
 'Foreign Key', 'Primary Key', 'Candidate Key', 'Composite Key', 'B'),

(2, 'Which command retrieves data from a table?',
 'INSERT', 'UPDATE', 'SELECT', 'DELETE', 'C'),

(2, 'What does SQL stand for?',
 'Structured Query Language',
 'Simple Question Language',
 'System Query Logic',
 'Standard Quick Language', 'A'),

-- PYTHON

(3, 'Which extension is used for Python files?',
 '.java', '.py', '.c', '.html', 'B'),

(3, 'Which function displays output in Python?',
 'scanf()', 'echo()', 'print()', 'display()', 'C'),

(3, 'Which symbol is used for comments in Python?',
 '//', '#', '/*', '--', 'B'),

(3, 'Which data type stores True or False?',
 'int', 'str', 'bool', 'float', 'C'),

(3, 'Which keyword defines a function in Python?',
 'function', 'define', 'def', 'fun', 'C'),

-- GENERAL KNOWLEDGE

(4, 'What is the capital of India?',
 'Mumbai', 'New Delhi', 'Pune', 'Chennai', 'B'),

(4, 'Which planet is known as the Red Planet?',
 'Earth', 'Venus', 'Mars', 'Jupiter', 'C'),

(4, 'What is the national animal of India?',
 'Lion', 'Tiger', 'Elephant', 'Leopard', 'B'),

(4, 'How many continents are there?',
 'Five', 'Six', 'Seven', 'Eight', 'C'),

(4, 'Which is the largest ocean in the world?',
 'Indian Ocean', 'Atlantic Ocean',
 'Arctic Ocean', 'Pacific Ocean', 'D');

-- ==========================================
-- END OF DATABASE FILE
-- ==========================================
