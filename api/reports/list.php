<?php
declare(strict_types=1);
require_once __DIR__ . '/../helpers.php';
require_once __DIR__ . '/../db.php';

try {
    $db = Database::getInstance();
    $table = Database::table('reports');
    $rows = $db->query("SELECT id, target_type, target_id, reason, status, created_at FROM `$table` ORDER BY created_at DESC LIMIT 100")->fetchAll();
    json_response(['success' => true, 'reports' => $rows]);
} catch (Throwable $e) {
    json_response(['success' => false, 'error' => $e->getMessage()], 500);
}
?>
