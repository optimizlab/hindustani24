<?php
$host = $_SERVER['HTTP_HOST'] ?? 'localhost';
$is_localhost = ($host === 'localhost' || $host === '127.0.0.1' || strpos($host, '192.168.') === 0);

if ($is_localhost) {
    if (file_exists(__DIR__ . '/db.config.local.php')) {
        require_once __DIR__ . '/db.config.local.php';
    } else {
        die('Local database configuration (db.config.local.php) is missing.');
    }
} else {
    if (file_exists(__DIR__ . '/db.config.prod.php')) {
        require_once __DIR__ . '/db.config.prod.php';
    } else {
        die('Production database configuration (db.config.prod.php) is missing.');
    }
}

if (!defined('DB_CHARSET')) {
    define('DB_CHARSET', 'utf8mb4');
}
if (!defined('DB_PREFIX')) {
    define('DB_PREFIX', 'h24_');
}
if (!defined('JWT_SECRET')) {
    define('JWT_SECRET', 'change_this_hindustani24_jwt_secret_in_prod');
}
?>
