
const beginMouseX = ref(0);
const beginMouseY = ref(0);
const beginWidth = ref(0);
const beginHeight = ref(0);
const width = ref(0);
const height = ref(0);

const resizeTarget = ref<HTMLElement>(null);
const workspace = ref<HTMLElement>(null);

const resizeMode = ref<{horizontal: boolean, vertical: boolean}>({horizontal: false, vertical: false});

function getWorkspaceMouseOffset(e: MouseEvent) {
    const workspaceRect = workspace.value.getBoundingClientRect();
    return {
        offsetX: e.clientX - workspaceRect.x,
        offsetY: e.clientY - workspaceRect.y,
    };
}

function onBeginResize(e: MouseEvent) {

    // console.log("qweqwe = ", qweqwe.value)
    console.log("e.target = ", e.target)
    const target: HTMLElement = ((e as any).target as HTMLElement)!;
    console.log("target.isResizable = ", target.isResizable)

    if (!(target as any).isResizable) {
        return;
    }
    resizeTarget.value = target;

    resizeMode.value.horizontal = (target as any).horizontal;
    resizeMode.value.vertical = (target as any).vertical;

    console.log("target.getBoundingClientRect() = ", target.getBoundingClientRect())

    const mouseOffset = getWorkspaceMouseOffset(e);
    console.log("e.offsetX = ", mouseOffset.offsetX)

    // qweqwe.value.style.width += e.offsetX;
    beginMouseX.value = mouseOffset.offsetX;
    beginMouseY.value = mouseOffset.offsetY;
    beginWidth.value = mouseOffset.offsetX - target.getBoundingClientRect().x + 3;
    beginHeight.value = mouseOffset.offsetY - target.getBoundingClientRect().y + 3;
    onMoveResize(e);
    window.addEventListener("mousemove", onMoveResize);
    window.addEventListener("mouseup", onEndResize);
}

function onEndResize(e: MouseEvent) {
    window.removeEventListener("mousemove", onMoveResize);
    window.removeEventListener("mouseup", onEndResize);
}

function onMoveResize(e: MouseEvent) {
    // console.log("qweqwe = ", qweqwe.value)
    // console.log("e.target = ", e.target)
    // console.log("e.offsetX = ", e.offsetX)
    // const target: HTMLElement = e.target;
    const mouseOffset = getWorkspaceMouseOffset(e);

    console.log("target.getBoundingClientRect() = ", resizeTarget.value.getBoundingClientRect())
    console.log("e.offsetX = ", mouseOffset.offsetX)
    width.value = beginWidth.value + (mouseOffset.offsetX - beginMouseX.value);
    height.value = beginHeight.value + (mouseOffset.offsetY - beginMouseY.value);

    if (resizeMode.value.horizontal) {
        resizeTarget.value.style.width = width.value + "px";
    }
    if (resizeMode.value.vertical) {
        resizeTarget.value.style.height = height.value + "px";
    }
    // qweqwe.value?.onres(qweqwe.value.x, qweqwe.value.y)
}

export class WorkspaceMouseEvents {
    static Enable(workspace_: HTMLElement) {
        workspace.value = workspace_;
        workspace.value.addEventListener("mousedown", onBeginResize);
    }
}
