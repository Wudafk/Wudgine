<template>
  <div class="editors-list-container">
    editorList: {{editorList}}
    editorList[1]: {{editorList[1]}}
  </div>
</template>

<script setup lang="ts">
const editorList = ref<string[]>([]);

function QWE() {
  // JavaScript-код, выполняемый в контексте Ultralight
  function fetchData(url) {
    console.log("1 fetchData")
    console.log("2 fetchData: url = " + url)
    // 1. Выполняем GET-запрос
    fetch(url)
        .then(response => {
          console.log("3 fetchData")

          // 2. Проверяем статус HTTP-ответа
          if (!response.ok) {
            // Выбрасываем ошибку, если статус не 2xx
            throw new Error(`HTTP error! Status: ${response.status}`);
          }
          console.log("4 fetchData")

          return response.text();

          // 3. Возвращаем промис для парсинга JSON
          return response.json();
        })
        .then(data => {
          // 4. Обработка полученных данных
          console.log("Успешно получены данные:" + data);
          // Здесь можно обновить DOM или вызвать C++ функцию
          // window.backend.processData(JSON.stringify(data));
        })
        .catch(error => {
          // 5. Обработка ошибок сети или парсинга
          console.error("Произошла ошибка при Fetch запросе:" + error.message);
        });
  }

// Пример вызова для HTTPS-ресурса
  fetchData('https://raw.githubusercontent.com/Wudafk/impulse/refs/heads/main/README.md');
}

onMounted(() => {
  QWE();
  editorList.value = window.ProjectApp.GetEditorList();
})
</script>

<style scoped>
.plugin-container {
  position: relative;
  border: 1px solid #ccc;
  min-height: 200px;
  background: #f0f0f0;
}
.loading-overlay {
  display: flex;
  justify-content: center;
  align-items: center;
  height: 100%;
}
.plugin-content {
  /* Стили для самого контента, если нужны */
}
</style>