// app/plugin.ts (НОВЫЙ ФАЙЛ)
import { defineComponent, h, resolveComponent } from 'vue';

// Это и есть наша "фабрика".
// Она не является Vue-компонентом. Это просто функция.
function createPluginComponent() {
    // Внутри мы определяем и возвращаем настоящий Vue-компонент
    return defineComponent({
        setup() {
            // Вся логика вашего плагина живет здесь
            function handleClick() {
                alert('Кнопка в плагине нажата!');
            }

            // setup возвращает render-функцию. Это низкоуровневый аналог <template>
            return () => {
                // 💡 ВАЖНО: Мы вызываем resolveComponent ЗДЕСЬ, внутри рендера.
                // К этому моменту функция будет выполняться уже в контексте Хоста.
                const UButton = resolveComponent('UButton');

                return h('div', { class: 'plugin-container' }, [
                    h('h4', 'Плагин Viewport работает!'),
                    h('p', 'Эта кнопка должна быть видна и стилизована.'),
                    h(UButton, {
                        color: 'primary',
                        variant: 'solid',
                        onClick: handleClick
                    }, () => 'Кнопка из плагина')
                ]);
            };
        }
    });
}

// Экспортируем нашу фабрику
export default createPluginComponent;