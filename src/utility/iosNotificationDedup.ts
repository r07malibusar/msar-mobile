import type { DisplayedNotification } from '@notifee/react-native';

const DEFAULT_MAX_IDS = 200;

export interface IosNotificationDedupDeps {
  getStoredIds: () => string[];
  setStoredIds: (ids: string[]) => void;
  getDisplayedNotifications: () => Promise<DisplayedNotification[]>;
  maxIds?: number;
}

export function extractRemoteMessageId(notification: DisplayedNotification['notification'] | undefined): string | undefined {
  const remote = notification?.remote;
  if (remote && typeof remote === 'object' && typeof remote.messageId === 'string' && remote.messageId.length > 0) {
    return remote.messageId;
  }
  return undefined;
}

export function createIosNotificationDeduplicator({
  getStoredIds,
  setStoredIds,
  getDisplayedNotifications,
  maxIds = DEFAULT_MAX_IDS,
}: IosNotificationDedupDeps) {
  let hydrated = false;
  const handledIds = new Set<string>();
  const inFlightIds = new Set<string>();

  function hydrate() {
    if (hydrated) {
      return;
    }
    hydrated = true;
    try {
      for (const id of getStoredIds()) {
        if (typeof id === 'string' && id.length > 0) {
          handledIds.add(id);
        }
      }
      trimHandledIds();
    }
    catch (error) {
      console.log('[PUSH] Failed to hydrate handled iOS message IDs:', error);
    }
  }

  function trimHandledIds() {
    while (handledIds.size > maxIds) {
      const oldest = handledIds.values().next().value;
      if (oldest === undefined) {
        break;
      }
      handledIds.delete(oldest);
    }
  }

  function persist() {
    try {
      setStoredIds(Array.from(handledIds));
    }
    catch (error) {
      console.log('[PUSH] Failed to persist handled iOS message IDs:', error);
    }
  }

  function markHandled(messageId?: string | null) {
    if (!messageId) {
      return;
    }
    hydrate();
    if (handledIds.has(messageId)) {
      return;
    }
    handledIds.add(messageId);
    trimHandledIds();
    persist();
  }

  async function recordDisplayedRemoteNotifications() {
    hydrate();
    try {
      const displayed = await getDisplayedNotifications();
      let added = false;
      for (const item of displayed) {
        const messageId = extractRemoteMessageId(item.notification);
        if (messageId && !handledIds.has(messageId)) {
          handledIds.add(messageId);
          added = true;
        }
      }
      if (added) {
        trimHandledIds();
        persist();
      }
    }
    catch (error) {
      // Fail open: never block notifications if querying Notification Center fails.
      console.log('[PUSH] Failed to query displayed iOS notifications:', error);
    }
  }

  async function shouldDisplayForegroundMessage(messageId?: string | null): Promise<boolean> {
    // Fail open when there is no unique message ID.
    if (!messageId) {
      return true;
    }
    hydrate();
    if (handledIds.has(messageId) || inFlightIds.has(messageId)) {
      return false;
    }

    inFlightIds.add(messageId);
    try {
      await recordDisplayedRemoteNotifications();
      if (handledIds.has(messageId)) {
        return false;
      }
      markHandled(messageId);
      return true;
    }
    finally {
      inFlightIds.delete(messageId);
    }
  }

  return {
    markHandled,
    recordDisplayedRemoteNotifications,
    shouldDisplayForegroundMessage,
  };
}
