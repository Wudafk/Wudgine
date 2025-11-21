import { defineEventHandler } from 'h3';

/**
 * Устанавливает необходимые заголовки CORS для всех ответов Dev-сервера,
 * гарантируя, что хост может импортировать модули.
 */
export default defineEventHandler((event) => {
    // Включение всех необходимых заголовков для CORS/модулей Vite
    event.node.res.setHeader('Access-Control-Allow-Origin', 'http://localhost:3000');
    // Или, для универсальности:
    // event.node.res.setHeader('Access-Control-Allow-Origin', '*');

    event.node.res.setHeader('Access-Control-Allow-Methods', 'GET,HEAD,PUT,PATCH,POST,DELETE');
    event.node.res.setHeader('Access-Control-Allow-Headers', 'Content-Type, X-Requested-With, Authorization');
    event.node.res.setHeader('Access-Control-Allow-Credentials', 'true');
});