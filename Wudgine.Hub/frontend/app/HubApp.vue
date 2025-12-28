<script setup lang="ts">
import AppHeader from "~/components/AppHeader.vue";

const items = [
  {
    label: 'Editors',
    icon: 'i-lucide-anvil',
    slot: 'editors'
  },
  {
    label: 'Projects',
    icon: 'i-lucide-pickaxe',
    slot: 'projects'
  }
]

const state = reactive({
  name: 'Benjamin Canac',
  username: 'benjamincanac',
  currentPassword: '',
  newPassword: '',
  confirmPassword: ''
})
</script>

<template>
  <div>
<!--    <UButton>qweqwe</UButton>-->
    <AppHeader></AppHeader>
    <UTabs :items="items">
      <template #editors>
        <EditorList/>
        <!--      <UForm :state="state" class="flex flex-col gap-4">-->
        <!--        <UFormField label="Name" name="name">-->
        <!--          <UInput v-model="state.name" class="w-full" />-->
        <!--        </UFormField>-->
        <!--        <UFormField label="Username" name="username">-->
        <!--          <UInput v-model="state.username" class="w-full" />-->
        <!--        </UFormField>-->
        <!--      </UForm>-->
      </template>

      <template #projects>
        <ProjectList/>

        <!--      <UForm :state="state" class="flex flex-col gap-4">-->
        <!--        <UFormField label="Current Password" name="current" required>-->
        <!--          <UInput v-model="state.currentPassword" type="password" required class="w-full" />-->
        <!--        </UFormField>-->
        <!--        <UFormField label="New Password" name="new" required>-->
        <!--          <UInput v-model="state.newPassword" type="password" required class="w-full" />-->
        <!--        </UFormField>-->
        <!--        <UFormField label="Confirm Password" name="confirm" required>-->
        <!--          <UInput v-model="state.confirmPassword" type="password" required class="w-full" />-->
        <!--        </UFormField>-->
        <!--      </UForm>-->
      </template>
    </UTabs>
  </div>
</template>
