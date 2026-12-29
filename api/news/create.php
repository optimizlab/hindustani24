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
    $sourceName = trim((string)($data['source_name'] ?? ''));
    $sourceUrl = trim((string)($data['source_url'] ?? ''));
    if ($title === '' || $sourceName === '' || $sourceUrl === '') {
        json_response(['success' => false, 'error' => 'title, source_name, and source_url are required'], 400);
    }

    $db = Database::getInstance();
    $table = Database::table('news');
    $id = (string)($data['id'] ?? generate_id('news'));

    $db->query(
        "INSERT INTO `$table`
         (id, title, summary, content, language, category, source_id, source_name, source_url, author, image_url, is_breaking, is_hero, is_sponsored, published_at, status)
         VALUES (:id, :title, :summary, :content, :language, :category, :source_id, :source_name, :source_url, :author, :image_url, :is_breaking, :is_hero, :is_sponsored, :published_at, :status)",
        [
            ':id' => $id,
            ':title' => $title,
            ':summary' => $data['summary'] ?? '',
            ':content' => $data['content'] ?? '',
            ':language' => $data['language'] ?? 'hi',
            ':category' => $data['category'] ?? 'india',
            ':source_id' => $data['source_id'] ?? null,
            ':source_name' => $sourceName,
            ':source_url' => $sourceUrl,
            ':author' => $data['author'] ?? '',
            ':image_url' => $data['image_url'] ?? null,
            ':is_breaking' => (int)($data['is_breaking'] ?? 0),
            ':is_hero' => (int)($data['is_hero'] ?? 0),
            ':is_sponsored' => (int)($data['is_sponsored'] ?? 0),
            ':published_at' => (int)($data['published_at'] ?? time()),
            ':status' => $data['status'] ?? 'published',
        ]
    );

    json_response(['success' => true, 'id' => $id], 201);
} catch (Throwable $e) {
    json_response(['success' => false, 'error' => $e->getMessage()], 500);
}
?>
