-- 创建数据库（如果不存在）
CREATE DATABASE IF NOT EXISTS chat;
USE chat;

-- 创建user表
DROP TABLE IF EXISTS `user`;
CREATE TABLE IF NOT EXISTS user (
    id INT PRIMARY KEY AUTO_INCREMENT,
    name VARCHAR(50) NOT NULL UNIQUE,
    password VARCHAR(50) NOT NULL,
    state ENUM('ONLINE', 'OFFLINE') DEFAULT 'OFFLINE'
);

-- 创建friend表
CREATE TABLE IF NOT EXISTS friend (
    userid INT NOT NULL,
    friendid INT NOT NULL,
    PRIMARY KEY (userid, friendid)
);

-- 创建allgroup表
CREATE TABLE IF NOT EXISTS allgroup (
    id INT PRIMARY KEY AUTO_INCREMENT,
    groupname VARCHAR(50) NOT NULL UNIQUE,
    groupdesc VARCHAR(200) DEFAULT ''
);

-- 创建groupuser表
CREATE TABLE IF NOT EXISTS groupuser (
    groupid INT NOT NULL,
    userid INT NOT NULL,
    grouprole ENUM('CREATOR', 'NORMAL') DEFAULT 'NORMAL',
    PRIMARY KEY (groupid, userid)
);

-- 创建offlinemessage表
CREATE TABLE IF NOT EXISTS offlinemessage (
    userid INT NOT NULL,
    message VARCHAR(500) NOT NULL
);

SHOW TABLES;