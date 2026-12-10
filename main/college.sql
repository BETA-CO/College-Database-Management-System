-- Create Database
CREATE DATABASE IF NOT EXISTS CollegeManagementSystem;

-- Select Database
USE CollegeManagementSystem;

-- 1. Main Management Table
CREATE TABLE IF NOT EXISTS MainManagement (
    id INT AUTO_INCREMENT PRIMARY KEY,
    username VARCHAR(50) NOT NULL UNIQUE,
    password_hex VARCHAR(100) NOT NULL
);

-- 2. Course Table
CREATE TABLE IF NOT EXISTS Course (
    course_id INT AUTO_INCREMENT PRIMARY KEY,
    course_name VARCHAR(100) NOT NULL,
    course_code VARCHAR(20) UNIQUE,
    department VARCHAR(100),
    duration VARCHAR(30),
    course_type VARCHAR(50),
    course_fees DECIMAL(10, 2),
    description VARCHAR(255)
);

-- 4. Details
INSERT INTO Course
(course_name, course_code, department, duration, course_type, course_fees, description)
VALUES
('Computer Engineering', 'CO101', 'Computer', '3 Years', 'Diploma', 45000.00, 'Study of computer hardware and software'),
('Information Technology', 'IT101', 'IT', '3 Years', 'Diploma', 42000.00, 'Study of information systems and technology'),
('Artificial Intelligence', 'AI101', 'Computer', '4 Years', 'Degree', 85000.00, 'Study of AI and machine learning'),
('Mechanical Engineering', 'ME101', 'Mechanical', '3 Years', 'Diploma', 40000.00, 'Study of mechanical systems'),
('Civil Engineering', 'CE101', 'Civil', '3 Years', 'Diploma', 38000.00, 'Study of construction and infrastructure');

-- 3. Department Table
CREATE TABLE IF NOT EXISTS Department (
    dept_id INT AUTO_INCREMENT PRIMARY KEY,
    dept_name VARCHAR(100) NOT NULL UNIQUE,
    dept_code VARCHAR(20) UNIQUE,
    hod_name VARCHAR(50),
    location VARCHAR(100),
    phonenumber VARCHAR(15),
    email VARCHAR(256),
    description VARCHAR(255)
);

-- Department Details
INSERT IGNORE INTO Department
(dept_name, dept_code, hod_name, location, phonenumber, email, description)
VALUES
('Computer', 'CO', NULL, 'Block A', NULL, 'computer@college.edu', 'Department of Computer Engineering and AI'),
('IT', 'IT', NULL, 'Block B', NULL, 'it@college.edu', 'Department of Information Technology'),
('Mechanical', 'ME', NULL, 'Block C', NULL, 'mechanical@college.edu', 'Department of Mechanical Engineering'),
('Civil', 'CE', NULL, 'Block D', NULL, 'civil@college.edu', 'Department of Civil Engineering');

-- 4. Employee Table
CREATE TABLE IF NOT EXISTS Employee (
    emp_id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    dept_id INT,
    address VARCHAR(100),
    age INT,
    phonenumber VARCHAR(15),
    email VARCHAR(256),
    FOREIGN KEY (dept_id)
        REFERENCES Department (dept_id)
);

-- 5. Student Table
CREATE TABLE IF NOT EXISTS Student (
    student_id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    gender VARCHAR(25),
    address VARCHAR(100),
    phonenumber VARCHAR(15),
    email VARCHAR(256),
    course_id INT,
    FOREIGN KEY (course_id)
        REFERENCES Course (course_id)
);
