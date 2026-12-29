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
    $videoUrl = trim((string)($data['video_url'] ?? ''));
    if ($title === '' || $videoUrl === '') {
        json_response(['success' => false, 'error' => 'title and video_url are required'], 400);
    }

    $db = Database::getInstance();
    $table = Database::table('videos');
    $id = generate_id('vid');

    $db->query(
        "INSERT INTO `$table` (id, category, language, title, caption, video_url, thumb_url, duration, views, related_article_id, published_at, status)
         VALUES (:id, :category, :language, :title, :caption, :video_url, :thumb_url, :duration, 0, :rel, :pub, 'published')",
        [
            ':id' => $id,
            ':category' => $data['category'] ?? 'india',
            ':language' => $data['language'] ?? 'hi',
            ':title' => $title,
            ':caption' => $data['caption'] ?? '',
            ':video_url' => $videoUrl,
            ':thumb_url' => $data['thumb_url'] ?? '',
            ':duration' => $data['duration'] ?? '0:45',
            ':rel' => $data['related_article_id'] ?? null,
            ':pub' => (int)($data['published_at'] ?? time()),
        ]
    );

    json_response(['success' => true, 'id' => $id], 201);
} catch (Throwable $e) {
    json_response(['success' => false, 'error' => $e->getMessage()], 500);
}
?>
