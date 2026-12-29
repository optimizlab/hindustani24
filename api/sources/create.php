<?php
declare(strict_types=1);
require_once __DIR__ . '/../helpers.php';
require_once __DIR__ . '/../db.php';

if (($_SERVER['REQUEST_METHOD'] ?? '') !== 'POST') {
    json_response(['success' => false, 'error' => 'Method not allowed'], 405);
}

try {
    $data = get_json_input();
    $name = trim((string)($data['name'] ?? ''));
    $baseUri = trim((string)($data['base_uri'] ?? ''));
    if ($name === '' || $baseUri === '') {
        json_response(['success' => false, 'error' => 'name and base_uri are required'], 400);
    }

    $db = Database::getInstance();
    $table = Database::table('sources');
    $id = (string)($data['id'] ?? generate_id('src'));

    $db->query(
        "INSERT INTO `$table` (id, name, base_uri, feed_url, category, country, language, status, score)
         VALUES (:id, :name, :base_uri, :feed_url, :category, :country, :language, :status, :score)",
        [
            ':id' => $id,
            ':name' => $name,
            ':base_uri' => $baseUri,
            ':feed_url' => $data['feed_url'] ?? $baseUri,
            ':category' => $data['category'] ?? 'india',
            ':country' => $data['country'] ?? 'IN',
            ':language' => $data['language'] ?? 'hi',
            ':status' => $data['status'] ?? 'published',
            ':score' => (float)($data['score'] ?? 1.0),
        ]
    );

    json_response(['success' => true, 'id' => $id], 201);
} catch (Throwable $e) {
    json_response(['success' => false, 'error' => $e->getMessage()], 500);
}
?>
