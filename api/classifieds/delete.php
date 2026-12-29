<?php
declare(strict_types=1);
require_once __DIR__ . '/../helpers.php';
require_once __DIR__ . '/../db.php';

try {
    $data = get_json_input();
    $id = trim((string)($_GET['id'] ?? $data['id'] ?? ''));
    if ($id === '') {
        json_response(['success' => false, 'error' => 'Missing id'], 400);
    }
    $db = Database::getInstance();
    $table = Database::table('classifieds');
    $db->query("DELETE FROM `$table` WHERE id = :id", [':id' => $id]);
    json_response(['success' => true, 'deleted' => $id]);
} catch (Throwable $e) {
    json_response(['success' => false, 'error' => $e->getMessage()], 500);
}
?>
