CREATE DATABASE IF NOT EXISTS CollegeManagementSystem;

USE CollegeManagementSystem;

CREATE TABLE IF NOT EXISTS MainManagement
(
    id INT AUTO_INCREMENT PRIMARY KEY,
    username VARCHAR(50) NOT NULL UNIQUE,
    password_hex VARCHAR(100) NOT NULL
);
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
    course_name VARCHAR(100) NOT NULL
);


-- 3. Employee Table
CREATE TABLE IF NOT EXISTS Employee (
    emp_id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    dept_id INT,
    address VARCHAR(100),
    age INT,
    phonenumber VARCHAR(15),
    email VARCHAR(256)
);


-- 4. Student Table
CREATE TABLE IF NOT EXISTS Student (
    student_id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    gender VARCHAR(10),
    address VARCHAR(100),
    phonenumber VARCHAR(15),
    email VARCHAR(256),
    course_id INT,

    FOREIGN KEY (course_id)
    REFERENCES Course(course_id)
);