<?php
declare(strict_types=1);
require_once __DIR__ . '/../helpers.php';
require_once __DIR__ . '/../db.php';

try {
    $id = trim((string)($_GET['id'] ?? ''));
    if ($id === '') {
        json_response(['success' => false, 'error' => 'Missing id'], 400);
    }
    $db = Database::getInstance();
    $table = Database::table('news');
    $row = $db->query("SELECT * FROM `$table` WHERE id = :id LIMIT 1", [':id' => $id])->fetch();
    if (!$row) {
        json_response(['success' => false, 'error' => 'Article not found'], 404);
    }
    json_response(['success' => true, 'article' => $row]);
} catch (Throwable $e) {
    json_response(['success' => false, 'error' => $e->getMessage()], 500);
}
?>
