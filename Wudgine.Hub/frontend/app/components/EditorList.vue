<script setup lang="ts">
import EditorListItem from "~/components/EditorListItem.vue";

const installedEditorList = ref<any[]>([]);
const downloadableEditorList = ref<any[]>([]);
const selectedDefaultEditor = ref<string>("");
const downloadingStatusMap = ref<Record<string, boolean>>({});
const downloadProgressMap = ref<Record<string, number>>({});

async function QWE() {
  // JavaScript-код, выполняемый в контексте Ultralight
  async function fetchData(url) {
    console.log("1 fetchData")
    console.log("2 fetchData: url = " + url)
    // 1. Выполняем GET-запрос
    return await fetch(url)
        .then(async response => {
          console.log("3 fetchData")

          // 2. Проверяем статус HTTP-ответа
          if (!response.ok) {
            // Выбрасываем ошибку, если статус не 2xx
            throw new Error(`HTTP error! Status: ${response.status}`);
          }
          console.log("4 fetchData")
          let txt = await response.text();
          console.log("json = " + txt)

          return txt;

          // const contentType = response.headers.get('content-type');
          // if (contentType.includes('application/json')) {
          //   // Сервер указал JSON -> вызываем .json()
          //   return response.json();
          // } else {
          //   return response.text();
          // }
        })
        .then(data => {
          // 4. Обработка полученных данных
          console.log("Успешно получены данные:" + data);
          // Здесь можно обновить DOM или вызвать C++ функцию
          // window.backend.processData(JSON.stringify(data));
          return data;
        })
        .catch(error => {
          // 5. Обработка ошибок сети или парсинга
          console.error("Произошла ошибка при Fetch запросе:" + error.message);
        });
  }

// Пример вызова для HTTPS-ресурса
//   downloadableEditorList.value = [{"id":"2016.1"}, {"id":"2016.2"}, {"id":"2016.3"}];
  let json = await fetchData('https://raw.githubusercontent.com/wudgine/releases/main/releases.json');
  console.log("json = " + json)
  downloadableEditorList.value = JSON.parse(json);
}

onMounted(() => {
  QWE();
  selectedDefaultEditor.value = "2026.0.1a";
  installedEditorList.value = window.ProjectApp?.GetEditorList()?.map(editorId => ({
    id: editorId
  })) || [];
  // installedEditorList.value = [{"id":"2016.1"}, {"id":"2016.2"}];
})

// --- 2. Вычисляемое свойство для объединенного списка ---
const editorList = computed(() => {
  const combinedMap = new Map<string, EditorItem & { isInstalled: boolean, isDownloadable: boolean }>();

  // a) Обрабатываем установленные редакторы
  installedEditorList.value.forEach(item => {
    combinedMap.set(item.id, {
      ...item,
      isInstalled: true,
      isDownloadable: false,
      isDefault: selectedDefaultEditor.value == item.id,
      isDownloading: downloadingStatusMap.value[item.id] === true,
      progressValue: downloadProgressMap.value[item.id] || 0,
    });
  });

  // b) Обрабатываем загружаемые редакторы (обновляем или добавляем)
  downloadableEditorList.value.forEach(item => {
    const existing = combinedMap.get(item.id);

    if (existing) {
      existing.isDefault = selectedDefaultEditor.value == item.id;

      // Редактор уже установлен, обновляем флаг
      // existing.isDownloadable = true;
      // Можно также обновить другие метаданные из более свежего списка
      Object.assign(existing, item);
      existing.isInstalled = true; // Сохраняем флаг, что он уже установлен
      existing.isDownloadable = false;
    } else {
      // Новый редактор, доступен только для скачивания
      combinedMap.set(item.id, {
        ...item,
        isInstalled: false,
        isDownloadable: true,
        isDefault: selectedDefaultEditor.value == item.id,
        isDownloading: downloadingStatusMap.value[item.id] === true,
        progressValue: downloadProgressMap.value[item.id] || 0,
      });
    }
  });

  // c) Преобразуем Map обратно в массив
  return Array.from(combinedMap.values());
});

function setDefaultEditor(editorVersion: string) {
  console.log("1 lol: editorVersion = ", editorVersion)
  selectedDefaultEditor.value = editorVersion;
}

function downloadAndInstallEditor(editorVersion: string) {
  console.log("downloadAndInstall EditorVersion = ", editorVersion)
  downloadingStatusMap.value[editorVersion] = true;
  handleClone(editorVersion);
}

function deleteEditor(editorVersion: string) {
  console.log("deleteEditor EditorVersion = ", editorVersion)

  window.deleteEditor(
      editorVersion               // Функция Promise.reject
  );

  const editorIdToDelete = editorVersion;

// Создаём новый массив, исключая элемент с нужным ID
  installedEditorList.value = installedEditorList.value.filter(item => {
    // Возвращаем true для всех элементов, чей id НЕ СОВПАДАЕТ
    return item.id !== editorIdToDelete;
  });
}


//==
// Глобальная функция-обработчик прогресса, вызываемая из C++
function updateCloneProgress(message) {
  // console.log(`Begin [Progress]`);
  // console.log(message);
  const cleanMessage = message.trim();
  let gitPercent = 0;          // Процент, который выдает Git (0-100)
  let overallProgress = 0;     // Итоговый процент для UI (0-100)

  // 1. Извлекаем процент из строки (например, 'Receiving objects: 75% (3/4)')
  // Регулярное выражение ищет число перед знаком '%'
  const percentMatch = cleanMessage.match(/(\d{1,3})%/);

  if (percentMatch && percentMatch[1]) {
    gitPercent = parseInt(percentMatch[1], 10);
  }

  let percent = 0.0;
  if (message.startsWith("Cloning into")) {
    percent = 10
  } else if (message.startsWith("Enumerating objects:")) {
    percent = 15
  } else if (message.startsWith("Counting objects:")) {
    percent = 20
  } else if (message.startsWith("Compressing objects:")) {
    percent = 25
  } else if (message.startsWith("Receiving objects:")) {
    // console.log("gitPercent = " + gitPercent)
    percent = (25 + (gitPercent * 0.75))
    // console.log("zzs percent = " + percent)
  }

  console.log(`End [Progress]`);
  for (const item in downloadingStatusMap.value) {
    // console.log(`item = ` + JSON.stringify(item));
    // console.log(`percent = ` + percent);

    if (!downloadProgressMap.value[item] || percent > downloadProgressMap.value[item]) {
      downloadProgressMap.value[item] = percent;
    }
  }
  // Эта функция обновляет UI, как в предыдущем примере
  // console.log(`[Progress] ${message.trim()}`);
}

/**
 * @brief Обертка, которая вызывает C++ функцию и возвращает Promise.
 * C++ функция (startGitCloneSimplified) ожидает 5 аргументов:
 * 1. URL
 * 2. LocalPath
 * 3. ProgressFunctionName (string)
 * 4. ResolveFunction (JS Function)
 * 5. RejectFunction (JS Function)
 */
function startGitClone(url, relativePath) {
  // 1. Возвращаем Promise
  return new Promise((resolve, reject) => {
    // 2. Вызываем C++ функцию, передавая ей resolve и reject
    window.startGitClone(
        url,
        relativePath,
        updateCloneProgress, // Глобальная функция для прогресса
        resolve,               // Функция Promise.resolve
        reject                 // Функция Promise.reject
    );

    // Примечание: C++ функция вернет undefined, но мы возвращаем Promise
    // из обертки JS.
  });
}

// --- Использование ---
async function handleClone(editorVersion: string) {
  const gitUrl = `https://github.com/Wudgine/release-${editorVersion}.git`;
  const relativePath = editorVersion;

  console.log("JS: Запуск клонирования...");

  try {
    // Вызываем JS-обертку, которая создает Promise
    const finalOutput = await startGitClone(gitUrl, relativePath);

    console.log("JS: УСПЕХ! Клонирование завершено.", finalOutput);
    const isAlreadyInstalled = installedEditorList.value.some(item => item.id === editorVersion);

    if (!isAlreadyInstalled) {
      // Добавляем НОВЫЙ объект в список установленных.
      // isInstalled теперь будет true в computed-свойстве editorList.
      installedEditorList.value.push({id: editorVersion});
      console.log(`Редактор ${editorVersion} успешно добавлен в список установленных.`);
    }
  } catch (error) {
    console.error("JS: ОШИБКА!", error);
  }

  downloadingStatusMap.value[editorVersion] = false;
  delete downloadingStatusMap.value[editorVersion];
}

// handleClone();
//==

</script>

<template>
  <div>
<!--    editorList: {{ editorList }}-->
    <EditorListItem v-for="item in editorList" :key="item.id" :item="item"
                    @downloadAndInstall="downloadAndInstallEditor" @setDefault="setDefaultEditor"
                    @deleteEditor="deleteEditor"
    ></EditorListItem>
  </div>
</template>
