<?php
declare(strict_types=1);
require_once __DIR__ . '/../helpers.php';
require_once __DIR__ . '/../db.php';

if (($_SERVER['REQUEST_METHOD'] ?? '') !== 'POST') {
    json_response(['success' => false, 'error' => 'Method not allowed'], 405);
}

try {
    $data = get_json_input();
    $title = trim((string)($data['title'] ?? ''));
    $price = trim((string)($data['price'] ?? ''));
    if ($title === '' || $price === '') {
        json_response(['success' => false, 'error' => 'title and price are required'], 400);
    }

    $db = Database::getInstance();
    $table = Database::table('classifieds');
    $id = generate_id('cls');

    $db->query(
        "INSERT INTO `$table` (id, category, language, title, description, price, location, seller_name, is_featured, is_verified, status)
         VALUES (:id, :category, :language, :title, :description, :price, :location, :seller_name, 0, 0, 'published')",
        [
            ':id' => $id,
            ':category' => $data['category'] ?? 'jobs',
            ':language' => $data['language'] ?? 'hi',
            ':title' => $title,
            ':description' => $data['description'] ?? '',
            ':price' => $price,
            ':location' => $data['location'] ?? 'New Delhi',
            ':seller_name' => $data['seller_name'] ?? 'Hindustani24 User',
        ]
    );

    json_response(['success' => true, 'id' => $id], 201);
} catch (Throwable $e) {
    json_response(['success' => false, 'error' => $e->getMessage()], 500);
}
?>
