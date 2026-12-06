CREATE DATABASE IF NOT EXISTS CollegeManagementSystem;

USE CollegeManagementSystem;

CREATE TABLE IF NOT EXISTS MainManagement
(
    id INT AUTO_INCREMENT PRIMARY KEY,
    username VARCHAR(50) NOT NULL UNIQUE,
    password_hex VARCHAR(100) NOT NULL
);